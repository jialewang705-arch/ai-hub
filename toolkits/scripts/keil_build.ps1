param(
    [Parameter(Mandatory = $true)]
    [string]$UvprojxPath,
    [switch]$Rebuild,
    [string]$Uv4Exe = ""
)

$ErrorActionPreference = "Stop"

# 1. 自动探测 Keil UV4.exe 路径（也可通过环境变量 KEIL_UV4_PATH 指定）
if ([string]::IsNullOrWhiteSpace($Uv4Exe)) {
    $candidates = @(
        $env:KEIL_UV4_PATH,
        "C:\Keil_v5\UV4\UV4.exe",
        "D:\Keil_v5\UV4\UV4.exe",
        "E:\Keil_v5\UV4\UV4.exe",
        "C:\Program Files\Keil_v5\UV4\UV4.exe"
    )
    foreach ($p in $candidates) {
        if (-not [string]::IsNullOrWhiteSpace($p) -and (Test-Path $p)) {
            $Uv4Exe = $p
            break
        }
    }
}

if ([string]::IsNullOrWhiteSpace($Uv4Exe) -or -not (Test-Path $Uv4Exe)) {
    Write-Error "未找到 Keil UV4.exe！请设置环境变量 KEIL_UV4_PATH 或传入 -Uv4Exe 参数。"
    exit 2
}

$ResolvedProj = (Resolve-Path $UvprojxPath).Path
$LogFile = Join-Path (Split-Path $ResolvedProj -Parent) "keil_build.log"
if (Test-Path $LogFile) { Remove-Item $LogFile -Force }

$ActionFlag = if ($Rebuild) { "-r" } else { "-b" }
Write-Host "[Keil CLI] Compiling: $ResolvedProj ($ActionFlag) ..."

# -j0 静默无弹窗后台编译，-o 输出编译日志供 AI 高效精读
$proc = Start-Process -FilePath $Uv4Exe -ArgumentList @($ActionFlag, "`"$ResolvedProj`"", "-j0", "-o", "`"$LogFile`"") -Wait -PassThru -NoNewWindow

if (-not (Test-Path $LogFile)) {
    Write-Error "编译未生成日志文件，UV4 退出码: $($proc.ExitCode)"
    exit 3
}

$lines = Get-Content $LogFile
# 仅过滤输出关键 Error / Warning 行与最终统计行，避免刷爆 AI 上下文
$diagnostics = $lines | Where-Object { $_ -match "(?i)(\berror\b|\bwarning\b|Error\(s\),\s*\d+\s*Warning\(s\)|Program Size:)" }

Write-Host "---------------- Build Summary ----------------"
foreach ($line in $diagnostics) {
    Write-Host $line
}
Write-Host "-----------------------------------------------"

# Keil UV4 ExitCode: 0=无错无警告, 1=仅有警告, >=2=存在编译/链接错误
if ($proc.ExitCode -ge 2) {
    exit 1
}
exit 0
