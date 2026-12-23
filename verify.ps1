param([string]$Exe, [string]$Path)
$ErrorActionPreference = 'Stop'
& $Exe --transitions $Path
if ($LASTEXITCODE) {throw "Export failed"}
$data = Get-Content -LiteralPath $Path -Raw | ConvertFrom-Json
if ($null -ne $data.transitionTimingMap) { throw "Unexpected state-to-curve mapping" }
$last = 0
foreach ($curve in $data.timingFunctions) {
    if ($curve.id -le $last -or $curve.cubicBezier.Count -ne 4) { throw "Invalid timing function" }
    $last = $curve.id
}
$count = 0
$positive = 0
$distinct = 0
$available = 0
foreach ($control in $data.controls) {
    foreach ($part in $control.parts) {
        $matrix = $part.durationMs
        if ($null -eq $matrix) { continue }
        $available++
        $n = $part.states.Count
        if ($matrix.Count -ne $n) { throw "Row count mismatch" }
        for ($i=0; $i -lt $n; ++$i) {
            if ($matrix[$i].Count -ne $n) { throw "Column count mismatch" }
            for ($j=0; $j -lt $n; ++$j) {
                $ms = $matrix[$i][$j]
                if ($null -eq $ms) { continue }
                if ($ms -lt 0) { throw "Negative duration" }
                $count++
                if ($ms -gt 0) { $positive++ }
                if ($i -ne $j) { $distinct++ }
                if ($control.class -eq 'BUTTON' -and $part.partId -eq 1 -and
                    (($i -eq 0 -and $j -eq 2) -or ($i -eq 2 -and $j -eq 0))) {
                    $direct = & $Exe --transition BUTTON 1 ($i+1) ($j+1) | ConvertFrom-Json
                    if ($LASTEXITCODE -or $direct.durationMs -ne $ms) { throw "Direction mismatch" }
                    Write-Output "BUTTON $i -> $j (zero-based) = $ms ms"
                }
            }
        }
    }
}
if (!$count -or $count -ne $data.durationCount) { throw "Duration count mismatch" }
Write-Output "$available parts, $count values, $distinct between different states, $positive positive"
