# Показує підсумок роботи симулятора: кількість команд, регістри, CF, стек.
param([string]$file, [int]$a = -1, [int]$b = -1)
$lines = Get-Content $file
$idx = ($lines | Select-String -SimpleMatch 'machine halted' | Select-Object -Last 1).LineNumber
if ($idx) { $lines[($idx - 1)..($idx)] | ForEach-Object { Write-Host $_ } }
$last = ($lines | Select-String -SimpleMatch 'registers:' | Select-Object -Last 1).LineNumber
$regs = @{}
if ($last) {
    $lines[$last..($last + 10)] | ForEach-Object {
        Write-Host $_
        if ($_ -match 'reg\[\s*(\d)\s*\]\s+(-?\d+)') { $regs[[int]$Matches[1]] = [int]$Matches[2] }
    }
}
if ($a -ge 0 -and $b -ge 0 -and $regs.Count -gt 0) {
    $lo = $regs[1] -band 0xFFFF; $hi = $regs[2] -band 0xFFFF
    $res = [int64]$hi * 65536 + $lo
    Write-Host ''
    Write-Host ("Результат: r2:r1 = {0}*65536 + {1} = {2}" -f $hi, $lo, $res)
    Write-Host ("Перевірка: {0} * {1} = {2}  ->  {3}" -f $a, $b, ([int64]$a * $b), $(if ($res -eq [int64]$a * $b) { 'ЗБІГАЄТЬСЯ' } else { 'НЕ ЗБІГАЄТЬСЯ' }))
}
