
$ErrorActionPreference = "Stop"

# Tao thu muc build neu chua co
New-Item -ItemType Directory -Force .\build | Out-Null

# Lay tat ca file .c trong thu muc src
$sources = Get-ChildItem -Path src -Filter *.c | ForEach-Object { "src/$($_.Name)" }
Write-Host "Cac file se bien dich:" $sources

# Bien dich va lien ket cac file C
avr-gcc -mmcu=atmega328p `
    -DF_CPU=16000000UL `
    -Os -Wall -Wextra -std=c11 `
    -Isrc `
    -Iinclude `
    $sources `
    -o build/distance_warning.elf

if ($LASTEXITCODE -ne 0) {
    Write-Host "BIEN DICH THAT BAI!" -ForegroundColor Red
    exit 1
}

# Tao file HEX de nap vao Arduino
avr-objcopy -O ihex -R .eeprom `
    build/distance_warning.elf `
    build/distance_warning.hex

if ($LASTEXITCODE -ne 0) {
    Write-Host "TAO FILE HEX THAT BAI!" -ForegroundColor Red
    exit 1
}

Write-Host "BUILD THANH CONG!" -ForegroundColor Green
Write-Host "File HEX: build/distance_warning.hex"
