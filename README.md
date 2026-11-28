# Distance Warning — Hệ thống cảnh báo khoảng cách trên ATmega328P

Bài tập lớn môn Vi xử lý. Hệ thống hoạt động giống **cảm biến lùi xe**: đo khoảng cách tới vật cản
bằng cảm biến siêu âm HC-SR04, hiển thị số cm lên LCD 16x2, đồng thời kêu còi và đổi màu LED
nhanh/chậm tùy theo vật cản ở gần hay xa.

Toàn bộ chương trình được viết bằng C **ở mức thanh ghi** trên Arduino Uno R3 (ATmega328P, 16 MHz),
**không dùng thư viện có sẵn** (không Arduino core, không thư viện LCD/I2C/ultrasonic).

> **Trạng thái:** phần mềm đã hoàn chỉnh và build không lỗi, không warning. Logic đã được kiểm tra
> bằng cách dò tay. **Chưa test trên phần cứng thật** với HC-SR04 (đang chờ cảm biến về).

---

## 1. Chức năng

| Vùng | Khoảng cách | LED RGB | Còi |
|---|---|---|---|
| `OUT_OF_RANGE` | > 50 cm, hoặc không có echo | tắt | im |
| `ZONE_1` | 36 – 50 cm | **xanh lá** nhấp nháy | bíp 100 ms / chu kỳ 1000 ms |
| `ZONE_2` | 21 – 35 cm | **vàng** (đỏ + xanh lá) nhấp nháy | bíp 100 ms / chu kỳ 500 ms |
| `ZONE_3` | 11 – 20 cm | **đỏ** nhấp nháy | bíp 50 ms / chu kỳ 250 ms |
| `ZONE_4` | ≤ 10 cm | **đỏ** sáng liên tục | kêu liên tục |

Màn hình LCD:

```
┌────────────────┐        ┌────────────────┐
│Distance:  25 cm│        │Distance:       │
│                │        │Out of range    │
└────────────────┘        └────────────────┘
   có vật cản               không có vật cản
```

---

## 2. Phần cứng

| Thành phần | Chân | Ghi chú |
|---|---|---|
| HC-SR04 — Trig | **PB0** | xung kích 12 µs |
| HC-SR04 — Echo | **PD2 (INT0)** | bắt cả cạnh lên và cạnh xuống bằng ngắt ngoài |
| Buzzer (active) | **PD3** | **active-low**: 5V → buzzer → PD3, LOW = kêu |
| LED RGB (cathode chung) | **PD5** (đỏ), **PD6** (xanh lá) | HIGH = sáng; không dùng kênh xanh dương |
| LCD 16x2 + backpack PCF8574T | **SDA (PC4), SCL (PC5)** | địa chỉ I2C **0x27**; P0=RS, P1=RW, P2=EN, P3=đèn nền, P4–P7=D4–D7 |

PD0/PD1 (UART) được để trống, dành cho việc nạp chương trình.

---

## 3. Kiến trúc phần mềm

```
                    ┌──────────────────────────┐
                    │          main.c          │   vòng lặp chính, không chặn (non-blocking)
                    └────────────┬─────────────┘
        ┌──────────────┬─────────┼──────────────┬──────────────┐
        ▼              ▼         ▼              ▼              ▼
  distance_zone      hcsr04     lcd          buzzer          rgb
  (phân vùng,     (đo bằng INT0  (HD44780
   chu kỳ bíp)     + Timer1)      4-bit)
                       │          │
                       ▼          ▼
                    timer1     lcd_i2c  (PCF8574)
                                  │
                                  ▼
                                 twi    (I2C master)
```

Header nằm trong `include/`, mã nguồn trong `src/`.

### 3.1. `timer1` — đồng hồ hệ thống

- **CTC mode 4**, prescaler 64, `OCR1A = 249` → ngắt `TIMER1_COMPA` mỗi **1 ms**.
  Mỗi tick của `TCNT1` = 64 / 16 MHz = **4 µs**, 250 tick = 1 ms.
- `timer1_get_millis()`: đọc biến đếm ms 32-bit một cách **nguyên tử** (lưu `SREG` → `cli()` →
  đọc → khôi phục `SREG`).
- `timer1_get_tick()`: trả về thời gian với độ phân giải **4 µs**, tính bằng `millis × 250 + TCNT1`.
  Hàm có xử lý **race condition**: nếu `TCNT1` vừa tràn về 0 nhưng ISR chưa kịp chạy (cờ `OCF1A`
  trong `TIFR1` đang bật và `TCNT1` còn nhỏ), hàm tự bù thêm 1 ms. Hàm chỉ **đọc** cờ, không xoá,
  để ISR vẫn chạy bình thường.

### 3.2. `hcsr04` — đo khoảng cách

- **Trigger:** kéo PB0 lên HIGH 12 µs (datasheet yêu cầu ≥ 10 µs).
- **Echo:** ngắt **INT0** cấu hình *any logical change* (`ISC01 = 0`, `ISC00 = 1`).
  Trong ISR, đọc `PIND2` để biết đây là cạnh lên hay cạnh xuống:
  - cạnh lên → lưu thời điểm bằng `timer1_get_tick()`;
  - cạnh xuống → tính độ rộng xung, bật cờ "có kết quả mới".
- Cờ `INTF0` được xoá bằng cách **ghi 1** (`EIFR = (1 << INTF0)`) trước khi bật ngắt, để tránh một
  lần ngắt "ma" lúc khởi động.
- `hcsr04_get_distance(&cm)`: đọc kết quả một cách nguyên tử, trả về 1 nếu có kết quả mới.
  Công thức: `cm = tick × 4 / 58` (nhân trước để không mất độ chính xác).
- Biến dùng chung giữa ISR và chương trình chính được khai báo `volatile`. Biến chỉ ISR dùng thì
  khai báo `static`.

### 3.3. `distance_zone` — phân vùng cảnh báo

- `distance_zone_get_zone(cm)`: so sánh với các ngưỡng `{50, 35, 20, 10}` để trả về `DistanceZone`.
- `distance_zone_beep_period(zone)`: chu kỳ bíp `{1000, 500, 250}` ms. Trả về 0 cho `ZONE_4` và
  `OUT_OF_RANGE`, vì hai vùng này không nhấp nháy.
- Thời gian kêu trong mỗi chu kỳ: `BEEP_ON_LONG_MS = 100`, `BEEP_ON_SHORT_MS = 50`.

### 3.4. `buzzer` và `rgb`

- `buzzer_init/on/off`: đã xử lý logic **active-low** bên trong module, nên `main` không cần quan tâm.
- `rgb_set_color(flags)`: nhận tổ hợp cờ bit `RGB_RED`, `RGB_GREEN`, `RGB_OFF`.
  Màu vàng = `RGB_RED | RGB_GREEN`.

### 3.5. `twi` → `lcd_i2c` → `lcd` — hiển thị

| Lớp | Nhiệm vụ |
|---|---|
| `twi` | I2C master 100 kHz. Kiểm tra mã trạng thái `TWSR` sau mỗi bước. **Mọi vòng chờ đều có timeout**, nên LCD bị lỏng dây cũng không làm treo chương trình. |
| `lcd_i2c` | Gửi một nibble qua PCF8574: đặt RS, bật đèn nền, tạo xung EN. |
| `lcd` | Giao tiếp HD44780 ở chế độ 4-bit: `lcd_init`, `lcd_set_cursor`, `lcd_clear`, `lcd_clear_line`, `lcd_print_text`, `lcd_print_number`. |

- `lcd_init` theo đúng trình tự khởi tạo 4-bit trong datasheet HD44780 (Figure 24).
- Các lệnh thường không cần `_delay`: mỗi nibble truyền qua I2C mất khoảng 270 µs, lâu hơn thời gian
  thực thi 37 µs của HD44780. Riêng lệnh Clear có chờ 2 ms.
- `lcd_print_number(n)`: in số 0–999 **căn phải, luôn đủ 3 ký tự**. Số 0 ở đầu được thay bằng dấu
  cách: `5` → `"  5"`, `105` → `"105"`. Nhờ vậy có thể ghi đè số cũ mà không phải xoá màn hình.
- Mọi hàm `lcd_*` trả về 1 nếu thành công, 0 nếu có lỗi I2C.

### 3.6. `main.c` — vòng lặp chính

Chương trình **không dùng `_delay` trong vòng lặp**. Mọi việc định thời đều so sánh với
`timer1_get_millis()` theo kiểu `now - last >= interval`. Phép trừ số không dấu vẫn đúng cả khi bộ
đếm bị tràn.

Mỗi **60 ms** (`HCSR04_CYCLE_MS`, chu kỳ đo tối thiểu của HC-SR04):

1. **Đọc kết quả của lần đo trước.** Có kết quả thì tính zone. Không có (timeout) thì zone là
   `OUT_OF_RANGE`.
2. **Phát trigger** cho lần đo mới.
3. **Cập nhật dòng 2 của LCD**, chỉ khi trạng thái out-of-range **vừa thay đổi**:
   ```c
   if ((previous_zone == OUT_OF_RANGE) != (current_zone == OUT_OF_RANGE))
   ```
   Điều kiện này tránh việc ghi I2C thừa và làm màn hình nhấp nháy.
4. **Cập nhật dòng 1**, cột 10–15: in số + `" cm"`, hoặc 6 dấu cách khi out of range.
   Hai nhánh ghi cùng số ký tự để không sót ký tự cũ.

Ở **mọi vòng lặp**, còi và LED được điều khiển theo `current_zone` bằng mẫu
`millis % period < on_time`. Nhờ vậy nhịp bíp đều, không phụ thuộc vào chu kỳ đo.

---

## 4. Yêu cầu của đề bài — đối chiếu

| Yêu cầu | Đáp ứng bằng |
|---|---|
| Lập trình mức thanh ghi, không thư viện | Tự viết driver cho Timer1, INT0, GPIO, TWI, PCF8574, HD44780 |
| **Timer1** | Đồng hồ 1 ms (CTC) + đo độ rộng xung echo với độ phân giải 4 µs |
| **Ngắt** | `TIMER1_COMPA_vect` (đếm thời gian), `INT0_vect` (bắt xung echo) |
| **Cảm biến** | HC-SR04 (siêu âm) |

---

## 5. Build và nạp

Yêu cầu: avr-gcc toolchain và avrdude có trong `PATH`.

```powershell
.\build.ps1          # build → build/distance_warning.hex
.\flash.ps1          # build + nạp qua COM9 (đổi cổng: .\flash.ps1 -Port COM5)
```

Trong VS Code: **Ctrl+Shift+B** chạy task *build + flash*.
Code được tự động format khi lưu, bằng clang-format theo file `.clang-format`.

---

## 6. Việc tiếp theo

- [ ] Test trên phần cứng thật khi có HC-SR04. Trong lúc chờ, có thể nối PD2 xuống GND để kiểm tra
      LCD có hiện `Out of range` không.
- [ ] Hiệu chỉnh ngưỡng khoảng cách và nhịp bíp sau khi test thực tế.
- [x] Dọn dẹp nhỏ: đặt tên hằng `HCSR04_CYCLE_MS` (60 ms), bỏ include thừa, xoá TODO cũ,
      sửa comment địa chỉ I2C.
- [ ] (Tùy chọn) Lọc nhiễu ±1 cm cho con số hiển thị. Bỏ các kết quả echo bất thường (> 9500 tick).
