param(
    [string]$Root = "."
)

$required = @(
    "README.md",
    "docs/00-roadmap.md",
    "firmware/CMakeLists.txt",
    "firmware/app/main.c",
    "firmware/app/uart_rx_service.c",
    "firmware/app/parser_task.c",
    "firmware/include/app_config.h"
)

$missing = @()
foreach ($path in $required) {
    $full = Join-Path $Root $path
    if (-not (Test-Path $full)) {
        $missing += $path
    }
}

if ($missing.Count -gt 0) {
    Write-Error "Missing required files: $($missing -join ', ')"
    exit 1
}

Write-Host "Repository structure looks OK."

