# Курсовий проект: трансляція тестових програм A01 компілятором a01c і запуск отриманих exe.
# Запускається з build.cmd, тому середовище MSVC (cl, link) уже налаштоване.
$ErrorActionPreference = 'Continue'
Remove-Item -Recurse -Force results -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force results | Out-Null
Copy-Item -Recurse tests\* results\
$a01c = Join-Path $PWD 'bin\a01c.exe'

function Translate([string]$file) {
    $name = [IO.Path]::GetFileNameWithoutExtension($file)
    $dir = Split-Path $file
    & $a01c $file 2>&1 | Out-File -Encoding ascii (Join-Path $dir "$name.translate.txt")
}

function Run-Program([string]$exe, [string[]]$inputs, [string]$tag) {
    $in = "$exe.$tag.in.txt"
    $out = "$exe.$tag.out.txt"
    [IO.File]::WriteAllText($in, ($inputs -join "`r`n") + "`r`n")
    cmd /c "`"$exe`" < `"$in`" > `"$out`" 2>&1"
    Add-Content -Encoding ascii $out "[exit code: $LASTEXITCODE]"
}

foreach ($t in 'linear', 'branch', 'cycle') { Translate (Join-Path $PWD "results\$t.a01") }
foreach ($f in Get-ChildItem results\errors -Filter *.a01) { Translate $f.FullName }

$r = Join-Path $PWD 'results'
Run-Program "$r\linear.exe" @('17', '5') '1'
Run-Program "$r\linear.exe" @('-8', '3') '2'
Run-Program "$r\linear.exe" @('5', '0') '3'
Run-Program "$r\branch.exe" @('5', '9', '3') '1'
Run-Program "$r\branch.exe" @('7', '7', '7') '2'
Run-Program "$r\branch.exe" @('20', '3', '-4') '3'
Run-Program "$r\cycle.exe" @('2', '5') '1'
Run-Program "$r\cycle.exe" @('3', '3') '2'
Get-ChildItem -Recurse results | Select-Object -ExpandProperty FullName
exit 0
