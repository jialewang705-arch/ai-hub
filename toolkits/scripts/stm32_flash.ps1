# STM32 SWD 通用烧录校验脚本（默认调用官方 STM32_Programmer_CLI，仅在用户明确授权烧录时执行）
# [备忘] STM32CubeIDE 2.1.1 内置 OpenOCD 搭配旧版 interface/stlink.cfg 会触发 swj-dp.tcl Infinite eval recursion；
#        若必须用 OpenOCD，请改用 -f interface/stlink-dap.cfg，或优先使用本脚本调用官方 STM32_Programmer_CLI。
param(
    [Parameter(Mandatory = $true)]
    [string]$ElfPath,
    [string]$Port = "SWD",
    [switch]$NoReset,
    [string]$CliExe = ""
)

$ErrorActionPreference = "Stop"

if (-not (Test-Path $ElfPath)) {
    Write-Error "未找到固件文件: $ElfPath"
    exit 2
}

if ([string]::IsNullOrWhiteSpace($CliExe)) {
    $bundleCli = Get-ChildItem "$env:LOCALAPPDATA\stm32cube\bundles\programmer\*\bin\STM32_Programmer_CLI.exe" -ErrorAction SilentlyContinue |
                 Sort-Object FullName -Descending | Select-Object -First 1 -ExpandProperty FullName
    $cmdCli = (Get-Command "STM32_Programmer_CLI.exe" -ErrorAction SilentlyContinue | Select-Object -First 1 -ExpandProperty Source)
    $candidates = @(
        $env:STM32_PROGRAMMER_CLI,
        $cmdCli,
        $bundleCli,
        "C:\Program Files\STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin\STM32_Programmer_CLI.exe",
        "D:\STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin\STM32_Programmer_CLI.exe"
    )
    foreach ($p in $candidates) {
        if (-not [string]::IsNullOrWhiteSpace($p) -and (Test-Path $p)) { $CliExe = $p; break }
    }
}

if ([string]::IsNullOrWhiteSpace($CliExe) -or -not (Test-Path $CliExe)) {
    Write-Error "未找到 STM32_Programmer_CLI.exe，请设置环境变量 STM32_PROGRAMMER_CLI 或传入 -CliExe 参数。"
    exit 3
}

$ResolvedElf = (Resolve-Path $ElfPath).Path
$cliArgs = @("-c", "port=$Port", "-w", $ResolvedElf, "-v")
if (-not $NoReset) { $cliArgs += "-rst" }

Write-Host "[STM32 Flash] $CliExe $($cliArgs -join ' ')"
& $CliExe @cliArgs
exit $LASTEXITCODE
