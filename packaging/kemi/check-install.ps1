# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Shenzhen Newlink Software Co., Ltd.
#
# KemiCAD install-dir regression check: run against dist or an installed directory.
# Exits non-zero if a shipped file, notice, metadata, or CLI smoke check fails.
param(
    [string] $InstallDir = 'C:\Program Files\KemiCAD',
    [switch] $RequireSigned
)

$failed = 0
function Check( [string] $name, [bool] $ok ) {
    if( $ok ) { Write-Output "PASS $name" } else { Write-Output "FAIL $name"; $script:failed++ }
}

# 1.0.1 renamed the main program kicad.exe -> kemicad.exe; shortcuts must follow
Check 'bin\kemicad.exe exists' ( Test-Path ( Join-Path $InstallDir 'bin\kemicad.exe' ) )
Check 'bin\kicad.exe (pre-1.0.1 name) absent' ( -not ( Test-Path ( Join-Path $InstallDir 'bin\kicad.exe' ) ) )
$wsh = New-Object -ComObject WScript.Shell
foreach( $lnk in @( ( Join-Path $env:PUBLIC 'Desktop\KemiCAD.lnk' ), ( Join-Path $env:USERPROFILE 'Desktop\KemiCAD.lnk' ),
                    ( Join-Path $env:ProgramData 'Microsoft\Windows\Start Menu\Programs\KemiCAD\KemiCAD.lnk' ),
                    ( Join-Path $env:APPDATA 'Microsoft\Windows\Start Menu\Programs\KemiCAD\KemiCAD.lnk' ) ) ) {
    if( Test-Path $lnk ) {
        $target = $wsh.CreateShortcut( $lnk ).TargetPath
        Check "shortcut $lnk -> bin\kemicad.exe" ( $target -like '*\bin\kemicad.exe' )
    }
}

$exes = @(
    'kemicad.exe',
    'kemicad-cli.exe',
    'eeschema.exe',
    'pcbnew.exe',
    'gerbview.exe',
    'pcb_calculator.exe',
    'pl_editor.exe'
)
foreach( $exeName in $exes ) {
    $exePath = Join-Path $InstallDir ( "bin\$exeName" )
    $exists = Test-Path -LiteralPath $exePath -PathType Leaf
    Check "bin\$exeName exists" $exists
    if( $exists ) {
        $vi = ( Get-Item -LiteralPath $exePath ).VersionInfo
        Check "bin\$exeName CompanyName" ( $vi.CompanyName -eq '深圳新智联软件有限公司' )
        Check "bin\$exeName FileVersion non-empty" ( -not [string]::IsNullOrWhiteSpace( $vi.FileVersion ) )
        if( $RequireSigned ) {
            $sig = Get-AuthenticodeSignature -FilePath $exePath
            Check "bin\$exeName Authenticode Valid" ( $sig.Status -eq 'Valid' )
        }
    }
}

$cli = Join-Path $InstallDir 'bin\kemicad-cli.exe'
Check 'bin\kicad-cli.exe (pre-1.0.1 name) absent' ( -not ( Test-Path ( Join-Path $InstallDir 'bin\kicad-cli.exe' ) ) )
# Without fontconfig's config every text render logs "Fontconfig error: Cannot load default config file"
Check 'etc\fonts\fonts.conf exists' ( Test-Path ( Join-Path $InstallDir 'etc\fonts\fonts.conf' ) )
Check 'share\kicad\schemas\api.v1.schema.json exists' `
      ( Test-Path ( Join-Path $InstallDir 'share\kicad\schemas\api.v1.schema.json' ) )

foreach( $noticeName in @( 'LICENSE.txt', 'THIRD-PARTY-NOTICES.txt' ) ) {
    $noticePath = Join-Path $InstallDir $noticeName
    $okNotice = ( Test-Path -LiteralPath $noticePath -PathType Leaf ) -and ( ( Get-Item -LiteralPath $noticePath ).Length -gt 0 )
    Check "$noticeName exists and non-empty" $okNotice
}

if( Test-Path $cli ) {
    # A fresh config dir is the state right after install; run twice to cover first and later runs
    $cfg = Join-Path ( [IO.Path]::GetTempPath() ) ( 'kemi-check-' + [Guid]::NewGuid() )
    try {
        foreach( $run in 1, 2 ) {
            $psi = New-Object Diagnostics.ProcessStartInfo $cli, 'version'
            $psi.UseShellExecute = $false
            $psi.RedirectStandardError = $true
            $psi.RedirectStandardOutput = $true
            $psi.EnvironmentVariables['KEMICAD_CONFIG_HOME'] = $cfg
            $psi.EnvironmentVariables['KICAD_CONFIG_HOME'] = $cfg
            $p = [Diagnostics.Process]::Start( $psi )
            $out = $p.StandardOutput.ReadToEnd(); $err = $p.StandardError.ReadToEnd(); $p.WaitForExit()
            Check "kemicad-cli version run $run exit 0" ( $p.ExitCode -eq 0 )
            Check "kemicad-cli version run $run stderr clean" `
                  ( $err -notmatch "couldn't be created|Directory ''|Fontconfig|schema file .* not found" )
            if( $err ) { Write-Output "  stderr: $($err.Trim())" }
        }

        $psiAr = New-Object Diagnostics.ProcessStartInfo $cli, 'pcb autoroute --check'
        $psiAr.UseShellExecute = $false
        $psiAr.RedirectStandardError = $true
        $psiAr.RedirectStandardOutput = $true
        $psiAr.EnvironmentVariables['KEMICAD_CONFIG_HOME'] = $cfg
        $psiAr.EnvironmentVariables['KICAD_CONFIG_HOME'] = $cfg
        $pAr = [Diagnostics.Process]::Start( $psiAr )
        $outAr = $pAr.StandardOutput.ReadToEnd(); $errAr = $pAr.StandardError.ReadToEnd(); $pAr.WaitForExit()
        Check 'kemicad-cli pcb autoroute --check exit 0' ( $pAr.ExitCode -eq 0 )
        Check 'kemicad-cli pcb autoroute --check stdout ok' ( $outAr.Trim() -eq 'autoroute: ok' )
        Check 'kemicad-cli pcb autoroute --check stderr clean' ( [string]::IsNullOrWhiteSpace( $errAr ) )

        $psiLic = New-Object Diagnostics.ProcessStartInfo $cli, 'license status'
        $psiLic.UseShellExecute = $false
        $psiLic.RedirectStandardError = $true
        $psiLic.RedirectStandardOutput = $true
        $psiLic.EnvironmentVariables['KEMICAD_CONFIG_HOME'] = $cfg
        $psiLic.EnvironmentVariables['KICAD_CONFIG_HOME'] = $cfg
        $pLic = [Diagnostics.Process]::Start( $psiLic )
        $outLic = $pLic.StandardOutput.ReadToEnd(); $errLic = $pLic.StandardError.ReadToEnd(); $pLic.WaitForExit()
        Check 'kemicad-cli license subcommand removed (exit non-zero)' ( $pLic.ExitCode -ne 0 )
    }
    finally {
        Remove-Item $cfg -Recurse -Force -ErrorAction SilentlyContinue
    }
}

if( $failed ) { Write-Output "$failed check(s) failed"; exit 1 }
Write-Output 'all checks passed'
