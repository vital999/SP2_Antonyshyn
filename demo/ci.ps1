# Перевірка демонстраційних .bat-файлів на чистій Windows: складає теку Demo з коду репозиторію,
# збирає програми через ті самі .bat, запускає сценарії показу з підготовленим введенням.
$ErrorActionPreference = 'Continue'
$repo = (Get-Location).Path
$D = Join-Path $env:USERPROFILE 'Desktop\Лаб Роботи\Demo'
New-Item -ItemType Directory -Force $D | Out-Null
Copy-Item -Recurse -Force demo\pkg\* $D
New-Item -ItemType Directory -Force "$D\SP\src", "$D\SP_Kursova\bin", "$D\AK_Kursova\bin" | Out-Null
Copy-Item -Recurse -Force lab1, lab2, lab3, lab4, lab5, build.cmd "$D\SP\src"
Copy-Item -Recurse -Force tests "$D\SP\tests"
Copy-Item -Recurse -Force kp\src, kp\tests "$D\SP_Kursova"
$logs = Join-Path $repo 'demo-logs'
New-Item -ItemType Directory -Force $logs | Out-Null
$env:NOPAUSE = '1'
$fail = @()

function RunBat([string]$rel, [string]$name, [string[]]$inputs = @(), [string]$extra = '') {
    $bat = Join-Path $D $rel
    $in = Join-Path $logs "$name.in.txt"
    $out = Join-Path $logs "$name.txt"
    [IO.File]::WriteAllText($in, (($inputs + @('', '', '')) -join "`r`n"))
    cmd /c "chcp 65001 >nul & call `"$bat`" $extra < `"$in`" > `"$out`" 2>&1"
    $code = $LASTEXITCODE
    Write-Host "==== $name (exit $code)"
    Get-Content -Encoding UTF8 $out | ForEach-Object { Write-Host $_ }
    return $code
}

if ((RunBat '0_Перевірка.bat' 'check') -ne 0) { }
if ((RunBat 'SP\Зібрати_з_коду.bat' 'sp_build') -ne 0) { $fail += 'sp_build' }
if ((RunBat 'SP_Kursova\Зібрати_транслятор.bat' 'kp_build') -ne 0) { $fail += 'kp_build' }
if ((RunBat 'AK_Kursova\Зібрати.bat' 'ak_build') -ne 0) { $fail += 'ak_build' }
RunBat 'SP\ЛР1_x86.bat' 'sp_lr1_x86' @('1200', '-45', '3001') | Out-Null
RunBat 'SP\ЛР1_x64.bat' 'sp_lr1_x64' @('40000', '32767', '127', '32767') | Out-Null
RunBat 'SP\ЛР3.bat' 'sp_lr3' @('Hello world from DLL', '', 'a  b   c d', '') | Out-Null
RunBat 'SP\ЛР4.bat' 'sp_lr4_linear' @() '1' | Out-Null
RunBat 'SP\ЛР4.bat' 'sp_lr4_lexerr' @() '4' | Out-Null
RunBat 'SP\ЛР5.bat' 'sp_lr5_multi' @() '7' | Out-Null
RunBat 'SP\ЛР5.bat' 'sp_lr5_my' @() '8' | Out-Null
RunBat 'SP_Kursova\Транслятор.bat' 'kp_linear' @('17', '5') '1' | Out-Null
RunBat 'SP_Kursova\Транслятор.bat' 'kp_semantic' @() '6' | Out-Null
RunBat 'SP_Kursova\Транслятор.bat' 'kp_my' @('10') '7' | Out-Null
RunBat 'AK_Kursova\Множення.bat' 'ak_mult' @() '123 456' | Out-Null
RunBat 'AK_Kursova\Множення.bat' 'ak_mult_max' @('32767', '32767') | Out-Null
RunBat 'AK_Kursova\Тести.bat' 'ak_t07' @() '7' | Out-Null
RunBat 'AK_Kursova\Тести.bat' 'ak_t15' @() '15' | Out-Null
RunBat 'AK_Kursova\Помилки.bat' 'ak_errors' | Out-Null

foreach ($f in 'SP\bin\x64\lab4.exe', 'SP\bin\x86\lab1_x86.exe', 'SP_Kursova\bin\a01c.exe', 'SP_Kursova\work\linear.exe', 'AK_Kursova\bin\asm.exe', 'AK_Kursova\bin\sim.exe') {
    if (-not (Test-Path (Join-Path $D $f))) { $fail += "missing $f" }
}
New-Item -ItemType Directory -Force demo-bin | Out-Null
Copy-Item "$D\SP_Kursova\bin\a01c.exe", "$D\AK_Kursova\bin\asm.exe", "$D\AK_Kursova\bin\sim.exe" demo-bin -ErrorAction SilentlyContinue
if ($fail.Count) { Write-Host "FAILED: $($fail -join ', ')"; exit 1 }
Write-Host 'ALL DEMO CHECKS DONE'
exit 0
