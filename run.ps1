$ErrorActionPreference = 'Stop'
# Запуск програм ЛР1-ЛР3 з тестовими даними; протоколи і знімки - у теці results.
New-Item -ItemType Directory -Force results | Out-Null

function Run-Program([string]$exe, [string[]]$lines, [string]$name) {
    $dir = Split-Path $exe
    $in = Join-Path $PWD "results\$name.in.txt"
    $out = Join-Path $PWD "results\$name.txt"
    [IO.File]::WriteAllLines($in, $lines)
    Push-Location $dir
    cmd /c "$exe < $in > $out 2>&1"   # шляхи без пробілів
    $code = $LASTEXITCODE
    Pop-Location
    Add-Content -Path $out -Value "`n[exit code: $code]"
    Write-Host "---- $name (exit $code)"
    Get-Content $out
}

Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @"
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
public static class Win {
    [DllImport("user32.dll", CharSet = CharSet.Unicode)] public static extern IntPtr FindWindow(string cls, string title);
    [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
    [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr hdc, uint flags);
    [DllImport("user32.dll")] public static extern IntPtr SendMessage(IntPtr h, uint msg, IntPtr w, IntPtr l);
    public struct RECT { public int Left, Top, Right, Bottom; }
    public static void Capture(IntPtr h, string path) {
        RECT r; GetWindowRect(h, out r);
        using (var bmp = new Bitmap(r.Right - r.Left, r.Bottom - r.Top)) {
            using (var g = Graphics.FromImage(bmp)) {
                IntPtr hdc = g.GetHdc(); PrintWindow(h, hdc, 2); g.ReleaseHdc(hdc);
            }
            bmp.Save(path, ImageFormat.Png);
        }
    }
}
"@

function Capture-MessageBox([string]$exe, [string]$title, [string]$png) {
    $p = Start-Process -FilePath $exe -PassThru
    $h = [IntPtr]::Zero
    for ($i = 0; $i -lt 60 -and $h -eq [IntPtr]::Zero; $i++) {
        Start-Sleep -Milliseconds 250
        $h = [Win]::FindWindow("#32770", $title)
    }
    if ($h -eq [IntPtr]::Zero) { throw "MessageBox '$title' not found" }
    Start-Sleep -Seconds 1
    [Win]::Capture($h, (Join-Path $PWD $png))
    [Win]::SendMessage($h, 0x0010, [IntPtr]::Zero, [IntPtr]::Zero) | Out-Null   # WM_CLOSE
    $p.WaitForExit(10000) | Out-Null
    Write-Host "---- $png captured, exit code $($p.ExitCode)"
}

foreach ($arch in 'x86', 'x64') {
    $bin = Join-Path $PWD "out\$arch"
    Run-Program "$bin\lab1_$arch.exe" @('1200', '-45', '3001') "lab1_${arch}_1"
    Run-Program "$bin\lab1_$arch.exe" @('-32768', '-128', '-32767') "lab1_${arch}_2"
    Run-Program "$bin\lab1_$arch.exe" @('40000', '32767', '127', '32767') "lab1_${arch}_3"
    Run-Program "$bin\lab1_$arch.exe" @('-7', '0', '-5') "lab1_${arch}_4"
    Capture-MessageBox "$bin\lab2_$arch.exe" 'Користувачі ОС Windows' "results\lab2_${arch}_msgbox.png"
    Copy-Item "$bin\lab2.cod" "results\lab2_$arch.cod"
    Run-Program "$bin\implicit.exe" @('Hello world from DLL', '   System   programming   lab 3  ', 'one', '') "lab3_${arch}_implicit"
    Run-Program "$bin\explicit.exe" @('Dynamic link library', '  a  b   c d ', 'Windows', '') "lab3_${arch}_explicit"
    Copy-Item "$bin\wordcount_exports.txt" "results\lab3_${arch}_exports.txt"
    Copy-Item "$bin\dependents.txt" "results\lab3_${arch}_dependents.txt"
}
# ЛР4-5: лексичний і синтаксичний аналіз тестових програм мовою A01 (збірка x64)
New-Item -ItemType Directory -Force results\lab45 | Out-Null
Copy-Item -Recurse -Force tests\* results\lab45\
foreach ($f in Get-ChildItem -Recurse results\lab45 -Filter *.a01) {
    $name = [IO.Path]::GetFileNameWithoutExtension($f.Name)
    $dir = $f.DirectoryName
    & "$PWD\out\x64\lab4.exe" $f.FullName 2>&1 | Out-File -Encoding ascii "$dir\$name.lab4.txt"
    Copy-Item "$dir\$name.err" "$dir\$name.lexerr"
    & "$PWD\out\x64\lab5.exe" $f.FullName 2>&1 | Out-File -Encoding ascii "$dir\$name.lab5.txt"
}
Get-ChildItem results
exit 0
