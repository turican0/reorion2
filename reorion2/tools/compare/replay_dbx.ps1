# Wave 183: replays a record_dbx.ps1 session in my DOSBox-X and compares the saves it
# writes with the recorded ones.
#
#   .\replay_dbx.ps1 -Name regression001 [-Secs 900] [-Frames]
#
# Output: C:\prenos\reorion2Data\<Name>\replay\ (stderr, saves, frames with -Frames).
# The game dir saves are backed up and restored; the start state is the session's
# before\ (the game dir as it was when the record started).
#   -FromSave n  start from archived save n (CONTINUE), then the steps recorded after it
param(
    [Parameter(Mandatory = $true)][string]$Name,
    [int]$Secs = 900,
    [int]$FromSave = 0,
    [switch]$Frames,
    [switch]$StepFrames,  # frame before each press (<label>_a.raw) and 300 ms after release (_b)
    [switch]$Gameplay,    # GAMEPLAY input.txt (the values the game read) - no clicks, frames compared
    [string[]]$CtlExtra,  # extra ctl lines, e.g. "DUMPREGS cond=eip:0x003487A0 label=rng" (into ctl_log.txt)
    [switch]$Slow,        # GAMEPLAY with the conf's core and cycles=auto (no speed-ups)
    [int]$Cycles = 100000,  # GAMEPLAY: fixed cycles per emulated ms and no waiting for the real time: the run does not
                          # depend on the load of the computer; 0 = the conf's cycles=auto
    [switch]$NormalCore,  # GAMEPLAY: the interpreter instead of the dynamic core (several times slower, same result)
    [switch]$V150,        # the 1.50 patch (ORION150.EXE in mastori2_150), output to replay150\
    [string]$OutDir = ""  # another output dir (probe runs: replay150\ keeps the reference frames)
)
$ErrorActionPreference = "Stop"
$game = "C:\prenos\mastori2"
$dbx = "C:\prenos\dosbox-x-reorion2\bin\x64\Release\dosbox-x.exe"
$conf = "C:\prenos\reorion2\reorion2\tools\compare\moo2_sondy.conf"
$sess = "C:\prenos\reorion2Data\$Name"
$out = "$sess\replay"
$savepos = "$sess\savepos.txt"
$live = "$sess\live.txt"   # wave 185: the sources the record has not, from the first replay
if ($V150) {
    $game = "C:\prenos\mastori2_150"
    $conf = "C:\prenos\reorion2\reorion2\tools\compare\moo2_150_sondy.conf"
    $out = "$sess\replay150"
    $savepos = "$sess\savepos150.txt"
    $live = "$sess\live150.txt"
    $env:DOSBOX_MOO2_DSEG = "21E000"   # 1.50: data object 0x8000 higher (C address + 0x21E000)
}
if ($OutDir) { $out = $OutDir }
if (-not (Test-Path "$sess\record.cfg")) { throw "no $sess\record.cfg" }
if (Test-Path $out) { Get-ChildItem $out -File -Recurse | ForEach-Object { [IO.File]::Delete($_.FullName) } }
New-Item -ItemType Directory -Force "$out\saves", "$out\keep" | Out-Null

# GAMEPLAY runs in a game dir of its own, so several replays can run at once and the real one stays as it is:
# hard links to the files the game only reads, copies of the small ones
if ($Gameplay) {
    $own = "$out\game"
    New-Item -ItemType Directory -Force $own | Out-Null
    foreach ($f in (Get-ChildItem $game -File)) {
        if ($f.Length -ge 1MB -or $f.Extension -eq ".LBX") { New-Item -ItemType HardLink -Path "$own\$($f.Name)" -Target $f.FullName | Out-Null }
        else { Copy-Item $f.FullName "$own\" }
    }
    foreach ($d in (Get-ChildItem $game -Directory)) { Copy-Item $d.FullName "$own\" -Recurse -Force }
    $mount = "mount c $($game.Replace('\', '/'))/"
    $text = Get-Content $conf
    if (-not ($text | Where-Object { $_.Trim() -eq $mount })) { throw "no '$mount' in $conf" }
    $text = $text | ForEach-Object { if ($_.Trim() -eq $mount) { "mount c `"$($own.Replace('\', '/'))/`"" } else { $_ } }
    Set-Content -Encoding ascii "$out\dosbox.conf" $text
    $conf = "$out\dosbox.conf"
    $game = $own
}

# back up every small game file (saves, MOX.SET, lastrace.rac, HOF.M2), put the record's
# start state in
$tStart = Get-Date
Get-ChildItem $game -File | Where-Object { $_.Length -lt 1MB -and $_.Extension -ne ".LBX" } | ForEach-Object { Copy-Item $_.FullName "$out\keep\" -Force }
foreach ($f in (Get-ChildItem $game -File | Where-Object { $_.Name -match '^SAVE\d+\.GAM$' })) { [IO.File]::Delete($f.FullName) }
Get-ChildItem "$sess\before" -File | ForEach-Object { Copy-Item $_.FullName "$game\" -Force }

$o = $out.Replace("\", "/")
$lines = @("OUTPUT file=$o/ctl_log.txt", "RECORDINPUT file=$o/saves.txt saves=$($game.Replace('\', '/')) savedir=$o/saves")
if ($Frames) { New-Item -ItemType Directory -Force "$out\frames" | Out-Null; $lines += "DUMPFRAME cond=eip:0x00349814 framebuf=vram width=640 height=480 dir=$o/frames" }
$all = Get-Content "$sess\record.cfg"
$skipSteps = 0
$recSavesSkip = 0
if ($FromSave -gt 0) {
    $m = $all | Select-String -Pattern "^# SAVE n=$FromSave slot=(\S+) file=(\S+) after=(\d+)" | Select-Object -First 1
    if (-not $m) { throw "no save $FromSave in record.cfg" }
    Copy-Item "$sess\saves\$($m.Matches[0].Groups[2].Value)" "$game\SAVE10.GAM" -Force
    $skipSteps = [int]$m.Matches[0].Groups[3].Value
    $recSavesSkip = $FromSave
    # intro skip + CONTINUE, as r2rec.py dbx does
    $lines += "SENDKEY cond=cycle_ge:40000000 key=esc", "SENDKEY cond=cycle_ge:90000000 key=esc",
              "SENDCLICK seq=1 after=0x002A56F2 gapms=1000 key=c holdms=80 settlems=250 timeoutms=5000 label=kload"
}
if ($Gameplay) {
    New-Item -ItemType Directory -Force "$out\grframes" | Out-Null
    $gp = "GAMEPLAY file=$(("$sess\input.txt").Replace('\', '/')) frames=$o/grframes"
    if (Test-Path $live) { $gp += " live=$($live.Replace('\', '/'))" }
    $lines += $gp
} else {
    $lines += ($all | Where-Object { $_ -match '^SENDCLICK' } | Select-Object -Skip $skipSteps)
}
if ($CtlExtra) { $lines += $CtlExtra }
Set-Content -Encoding ascii "$out\ctl.cfg" $lines
$env:DOSBOX_CTL_FILE = "$out\ctl.cfg"
if ($StepFrames) { New-Item -ItemType Directory -Force "$out\stepframes" | Out-Null; $env:DOSBOX_STEPFRAMES = "$out\stepframes" }
try {
    # wave 184: GAMEPLAY feeds every outside value the game reads (ticks, AIL ms, time),
    # so the emulation speed does not change the result - run at full speed
    # wave 185: silent (the cards are still emulated), the window on the left monitor without taking the focus
    # Start-Process joins the list with spaces, unquoted: a -set value with a space must carry its own quotes
    # (DOSBox-X ignores a negative windowposition: the left monitor is SDL display 2, position relative to it)
    $dbxArgs = @("-conf", $conf, "-set", '"mixer nosound=true"', "-set", '"sdl display=2"', "-set", '"sdl windowposition=40,40"')
    $env:SDL_WINDOW_NO_ACTIVATION_WHEN_SHOWN = "1"
    $env:SDL_AUDIODRIVER = "dummy"   # SDL2: no audio device at all, even if nosound were not taken
    if ($Gameplay -and -not $Slow) {
        if ($Cycles -gt 0) {
            $dbxArgs += "-set", "`"cpu cycles=fixed $Cycles`"", "-set", '"render frameskip=10"', "-set", '"render scaler=none"'
            $env:DOSBOX_TURBO = "1"
        }
        # the hooks work in the dynamic core too; nodhfpu = the FPU code of the interpreter, so the same rounding
        if (-not $NormalCore) { $dbxArgs += "-set", '"cpu core=dynamic_nodhfpu"' }
        $env:DOSBOX_FASTHOOK = "1"   # full ctl checks only at the hooked EIPs
        $env:DOSBOX_FASTVGA = "1"    # retrace waits end at once
    }
    # wave 184: the reads per source at every save - the port continues from a save with it
    if ($Gameplay) { $env:DOSBOX_GR_SAVEPOS = "$out\savepos.txt" }
    # every save copied as soon as the game closed it: saves\ misses one overwritten within a second
    if ($Gameplay) { New-Item -ItemType Directory -Force "$out\savecopy" | Out-Null; $env:DOSBOX_GR_SAVECOPY = "$out\savecopy" }
    # wave 185: the sources the record (and live150.txt) has not - clock, block tick, cursor -
    # go live to live.txt; the session keeps the first one, DOSBox and the port read it back
    if ($Gameplay) { $env:DOSBOX_GR_LIVELOG = "$out\live.txt" }
    $p = Start-Process $dbx -ArgumentList $dbxArgs -PassThru -RedirectStandardError "$out\dosbox_stderr.txt"
    try { $p.PriorityClass = 'BelowNormal' } catch {}   # wave 185: the user's own programs come first
    $last = (Select-String -Path "$sess\record.cfg" -Pattern '^SENDCLICK').Count
    $t0 = Get-Date
    while (-not $p.HasExited -and ((Get-Date) - $t0).TotalSeconds -lt $Secs) {
        Start-Sleep 2
        if (Select-String -Path "$out\dosbox_stderr.txt" -Pattern "CHAIN done" -Quiet) { Start-Sleep 8; break }
        # GAMEPLAY: done once every source ran out (the record ended) and 10 s passed
        if ($Gameplay -and (Select-String -Path "$out\dosbox_stderr.txt" -Pattern "END source" -ErrorAction SilentlyContinue).Count -ge 3) { Start-Sleep 3; break }
    }
    "replay ended after {0:0} s" -f ((Get-Date) - $t0).TotalSeconds
    if (-not $p.HasExited) { Stop-Process $p -Force }
} finally {
    Remove-Item env:DOSBOX_CTL_FILE -ErrorAction SilentlyContinue
    Remove-Item env:DOSBOX_STEPFRAMES -ErrorAction SilentlyContinue
    Remove-Item env:DOSBOX_TURBO -ErrorAction SilentlyContinue
    Remove-Item env:DOSBOX_FASTHOOK -ErrorAction SilentlyContinue
    Remove-Item env:DOSBOX_FASTVGA -ErrorAction SilentlyContinue
    Remove-Item env:DOSBOX_GR_SAVEPOS -ErrorAction SilentlyContinue
    Remove-Item env:DOSBOX_GR_SAVECOPY -ErrorAction SilentlyContinue
    Remove-Item env:DOSBOX_GR_LIVELOG -ErrorAction SilentlyContinue
    Remove-Item env:DOSBOX_MOO2_DSEG -ErrorAction SilentlyContinue
    Remove-Item env:SDL_WINDOW_NO_ACTIVATION_WHEN_SHOWN -ErrorAction SilentlyContinue
    Remove-Item env:SDL_AUDIODRIVER -ErrorAction SilentlyContinue
    # the session keeps the first savepos.txt and live.txt (never overwritten)
    if ($Gameplay -and (Test-Path "$out\savepos.txt") -and -not (Test-Path $savepos)) { Copy-Item "$out\savepos.txt" $savepos }
    if ($Gameplay -and (Test-Path "$out\live.txt") -and (Get-Item "$out\live.txt").Length -gt 0 -and -not (Test-Path $live)) {
        Copy-Item "$out\live.txt" $live
        "live values of the sources the record has not: $live"
    }
    Start-Sleep 1
    foreach ($f in (Get-ChildItem $game -File)) {
        if (($f.Name -match '^SAVE\d+\.GAM$') -or ($f.LastWriteTime -ge $tStart -and -not (Test-Path (Join-Path "$out\keep" $f.Name)))) { [IO.File]::Delete($f.FullName) }
    }
    if ($Gameplay) { Get-ChildItem $own -File -Recurse | ForEach-Object { [IO.File]::Delete($_.FullName) } }   # links and copies
    else { Get-ChildItem "$out\keep" -File | ForEach-Object { Copy-Item $_.FullName "$game\" -Force } }
}

Select-String -Path "$out\dosbox_stderr.txt" -Pattern "CHAIN done|STUCK|NOLOOP|DIFF" | ForEach-Object { $_.Line }
"steps pressed: " + (Select-String -Path "$out\dosbox_stderr.txt" -Pattern "CHAIN [pk]\d+:").Count + " / $($last - $skipSteps)"
# saves: compare by order
$rec = Get-ChildItem "$sess\saves" -File | Sort-Object Name | Select-Object -Skip $recSavesSkip
# GAMEPLAY: savecopy\ has every save, saves\ (the 1 s watch in emulated time) misses some
$repDir = if ($Gameplay) { "$out\savecopy" } else { "$out\saves" }
$rep = Get-ChildItem $repDir -File | Sort-Object Name
# wave 185: a replay save equal to any record save is named by it (the replay may skip some)
$recHash = @{}
for ($i = 0; $i -lt $rec.Count; $i++) { $recHash[(Get-FileHash $rec[$i].FullName -Algorithm MD5).Hash] = $i + 1 }
for ($i = 0; $i -lt [Math]::Max($rec.Count, $rep.Count); $i++) {
    $a = if ($i -lt $rec.Count) { $rec[$i] } else { $null }
    $b = if ($i -lt $rep.Count) { $rep[$i] } else { $null }
    if ($b) {
        $h = (Get-FileHash $b.FullName -Algorithm MD5).Hash
        if ($recHash.ContainsKey($h)) { "save $($i + 1): identical to record save $($recHash[$h])"; continue }
    }
    if (-not $a -or -not $b) { "save $($i + 1): record $($a.Name) / replay $($b.Name) - missing"; continue }
    $x = [IO.File]::ReadAllBytes($a.FullName); $y = [IO.File]::ReadAllBytes($b.FullName)
    $d = 0; $first = -1
    for ($k = 0; $k -lt [Math]::Min($x.Length, $y.Length); $k++) { if ($x[$k] -ne $y[$k]) { $d++; if ($first -lt 0) { $first = $k } } }
    "save $($i + 1): " + $(if ($d -eq 0 -and $x.Length -eq $y.Length) { "identical" } else { "differs in $d bytes (first at 0x{0:X})" -f $first })
}

if ($Gameplay) { python -I (Join-Path $PSScriptRoot "cmp_stepframes.py") "$sess\grframes" "$out\grframes" }
