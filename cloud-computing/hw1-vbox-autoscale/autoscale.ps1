$VBox = "C:\Program Files\Oracle\VirtualBox\VBoxManage.exe"

$MonitorVm = "ubuntuclc"
$CloneFrom = "ubuntuclc-template"
$NewVm     = "ubuntuclc-2"
$CpuFile   = "$env:USERPROFILE\clc_share\cpu_usage.txt"

$Window = New-Object System.Collections.ArrayList
$Scaled = $false

function Get-CpuValue {
    if (Test-Path $CpuFile) {
        $text = Get-Content $CpuFile -ErrorAction SilentlyContinue
        if ($text -match "^[0-9.]+$") {
            return [double]$text
        }
    }
    return $null
}

while ($true) {
    Write-Host "=============================="
    Write-Host ("[{0}] ACTIVE VM LIST" -f (Get-Date -Format "HH:mm:ss"))
    & $VBox list runningvms

    $cpu = Get-CpuValue
    if ($cpu -ne $null) {
        [void]$Window.Add($cpu)
        if ($Window.Count -gt 5) {
            $Window.RemoveAt(0)
        }

        $avg = ($Window | Measure-Object -Average).Average
        Write-Host ("CPU now = {0:N2}% / avg(5s) = {1:N2}%" -f $cpu, $avg)

        if (($Window.Count -eq 5) -and ($avg -gt 70) -and (-not $Scaled)) {
            Write-Host ">>> Auto-Scaling triggered!"

            & $VBox clonevm $CloneFrom --name $NewVm --register
            if ($LASTEXITCODE -eq 0) {
                & $VBox startvm $NewVm --type headless
                if ($LASTEXITCODE -eq 0) {
                    Write-Host ">>> New VM created and started: $NewVm"
                    $Scaled = $true
                } else {
                    Write-Host ">>> Failed to start cloned VM"
                }
            } else {
                Write-Host ">>> Failed to clone VM"
            }
        }
    } else {
        Write-Host "CPU data not available yet."
    }

    Start-Sleep -Seconds 1
}