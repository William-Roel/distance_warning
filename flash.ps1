param(
    [string]$Port = "COM9"   # đổi cổng khi chạy: .\flash.ps1 -Port COM5
)

# Luôn chạy từ thư mục chứa script để đường dẫn build/... đúng
Set-Location $PSScriptRoot

$avrdude = "avrdude"                      # nếu chưa có trong PATH, ghi đường dẫn đầy đủ tới avrdude.exe
$hex     = "build/distance_warning.hex"

# 1. Build
& "$PSScriptRoot\build.ps1"
if ($LASTEXITCODE -ne 0) {
    Write-Host "BUILD LOI, KHONG NAP." -ForegroundColor Red
    exit 1
}

# 2. Nap
Write-Host "Dang nap $hex len $Port ..."
& $avrdude -p atmega328p -c arduino -P $Port -b 115200 -U "flash:w:${hex}:i"
if ($LASTEXITCODE -ne 0) {
    Write-Host "NAP THAT BAI!" -ForegroundColor Red
    exit 1
}

Write-Host "NAP THANH CONG!" -ForegroundColor Green