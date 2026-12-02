; SPDX-License-Identifier: GPL-3.0-or-later
; Copyright (C) 2026 Shenzhen Newlink Software Co., Ltd.
; KemiCAD NSIS Windows x64 Installer Script (based on KiCad)

Unicode true
ManifestDPIAware true
!define APPNAME "KemiCAD"
!ifndef VERSION
!define VERSION "1.0.3"
!endif
!ifndef VI_VERSION
!define VI_VERSION "${VERSION}.0"
!endif
!ifndef DIST
!define DIST "D:\KiCad\build\dist"
!endif
!ifndef OUTDIR
!define OUTDIR "D:\KiCad\build\installer"
!endif
!ifndef SRCDIR
!define SRCDIR "..\.."
!endif
!define UNINSTKEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\KemiCAD"
SetCompressor /SOLID lzma
!ifdef SIGN_UNINST_CMD
!uninstfinalize '${SIGN_UNINST_CMD}' = 0
!endif
Name "${APPNAME} ${VERSION}"
!ifdef PERUSER
OutFile "${OUTDIR}\KemiCAD-${VERSION}-x64-peruser-test.exe"
!else
OutFile "${OUTDIR}\KemiCAD-${VERSION}-x64-setup.exe"
!endif
InstallDir "$PROGRAMFILES64\KemiCAD"
!ifdef PERUSER
RequestExecutionLevel user
!define REGROOT HKCU
!define SVC current
!else
RequestExecutionLevel admin
!define REGROOT HKLM
!define SVC all
!endif
InstallDirRegKey ${REGROOT} "${UNINSTKEY}" "InstallLocation"
!include "MUI2.nsh"
!include "x64.nsh"
!include "LogicLib.nsh"
!include "FileFunc.nsh"
!define MUI_ICON "${SRCDIR}\resources\bitmaps_png\icons\icon_kicad.ico"
!define MUI_UNICON "${SRCDIR}\resources\bitmaps_png\icons\icon_kicad.ico"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "${SRCDIR}\LICENSE"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "SimpChinese"
!insertmacro MUI_LANGUAGE "English"
VIProductVersion "${VI_VERSION}"
VIAddVersionKey /LANG=${LANG_SIMPCHINESE} "ProductName" "KemiCAD"
VIAddVersionKey /LANG=${LANG_SIMPCHINESE} "CompanyName" "深圳新智联软件有限公司"
VIAddVersionKey /LANG=${LANG_SIMPCHINESE} "FileVersion" "${VERSION}"
VIAddVersionKey /LANG=${LANG_SIMPCHINESE} "ProductVersion" "${VERSION}"
VIAddVersionKey /LANG=${LANG_SIMPCHINESE} "FileDescription" "KemiCAD ${VERSION} 安装程序 (基于 KiCad 开源软件, GPL-3.0)"
VIAddVersionKey /LANG=${LANG_SIMPCHINESE} "LegalCopyright" "Copyright (C) 深圳新智联软件有限公司; based on KiCad, GPL-3.0-or-later"
Function .onInit
  ${If} ${RunningX64}
    SetRegView 64
  ${Else}
    MessageBox MB_OK|MB_ICONSTOP "KemiCAD 需要 64 位 Windows。" /SD IDOK
    Abort
  ${EndIf}
FunctionEnd
Function un.onInit
  SetRegView 64
FunctionEnd
Function RollbackInstall
  RMDir /r "$INSTDIR\bin"
  RMDir /r "$INSTDIR\share"
  RMDir /r "$INSTDIR\etc"
  Delete "$INSTDIR\LICENSE.txt"
  Delete "$INSTDIR\THIRD-PARTY-NOTICES.txt"
  RMDir "$INSTDIR"
FunctionEnd
Section "KemiCAD" SecMain
  SectionIn RO
  SetShellVarContext ${SVC}
  SetOutPath "$INSTDIR"
  ; 1.0.1 renamed the CLI; drop the pre-1.0.1 binary on upgrade
  Delete "$INSTDIR\bin\kicad-cli.exe"
  ; 1.0.1 renamed the main program to kemicad.exe; drop the pre-1.0.1 kicad.exe on upgrade
  Delete "$INSTDIR\bin\kicad.exe"
  File /r "${DIST}\bin"
  File /r "${DIST}\share"
  ; fontconfig resolves ..\etc\fonts\fonts.conf from bin; without it text metrics differ from the build
  File /r "${DIST}\etc"
  File "/oname=LICENSE.txt" "${SRCDIR}\LICENSE"
  File "/oname=THIRD-PARTY-NOTICES.txt" "${SRCDIR}\packaging\kemi\THIRD-PARTY-NOTICES.txt"
  WriteUninstaller "$INSTDIR\uninstall.exe"
  CreateDirectory "$SMPROGRAMS\KemiCAD"
  CreateShortcut "$SMPROGRAMS\KemiCAD\KemiCAD.lnk" "$INSTDIR\bin\kemicad.exe"
  CreateShortcut "$SMPROGRAMS\KemiCAD\卸载 KemiCAD.lnk" "$INSTDIR\uninstall.exe"
  CreateShortcut "$DESKTOP\KemiCAD.lnk" "$INSTDIR\bin\kemicad.exe"
  ${GetSize} "$INSTDIR" "/S=0K" $0 $1 $2
  IntFmt $0 "0x%08X" $0
  WriteRegStr ${REGROOT} "${UNINSTKEY}" "DisplayName" "${APPNAME}"
  WriteRegStr ${REGROOT} "${UNINSTKEY}" "DisplayVersion" "${VERSION}"
  WriteRegStr ${REGROOT} "${UNINSTKEY}" "Publisher" "深圳新智联软件有限公司"
  WriteRegStr ${REGROOT} "${UNINSTKEY}" "DisplayIcon" "$INSTDIR\bin\kemicad.exe"
  WriteRegStr ${REGROOT} "${UNINSTKEY}" "InstallLocation" "$INSTDIR"
  WriteRegStr ${REGROOT} "${UNINSTKEY}" "URLInfoAbout" "https://www.kemibot.com/"
  WriteRegStr ${REGROOT} "${UNINSTKEY}" "UninstallString" '"$INSTDIR\uninstall.exe"'
  WriteRegStr ${REGROOT} "${UNINSTKEY}" "QuietUninstallString" '"$INSTDIR\uninstall.exe" /S'
  WriteRegDWORD ${REGROOT} "${UNINSTKEY}" "EstimatedSize" $0
  WriteRegDWORD ${REGROOT} "${UNINSTKEY}" "NoModify" 1
  WriteRegDWORD ${REGROOT} "${UNINSTKEY}" "NoRepair" 1
  ; App Paths: lets Win+R / Start run "kemicad"
  WriteRegStr ${REGROOT} "Software\Microsoft\Windows\CurrentVersion\App Paths\kemicad.exe" "" "$INSTDIR\bin\kemicad.exe"
  WriteRegStr ${REGROOT} "Software\Microsoft\Windows\CurrentVersion\App Paths\kemicad.exe" "Path" "$INSTDIR\bin"
SectionEnd
Section "Uninstall"
  SetShellVarContext ${SVC}
  Delete "$DESKTOP\KemiCAD.lnk"
  RMDir /r "$SMPROGRAMS\KemiCAD"
  RMDir /r "$INSTDIR\bin"
  RMDir /r "$INSTDIR\share"
  RMDir /r "$INSTDIR\etc"
  Delete "$INSTDIR\LICENSE.txt"
  Delete "$INSTDIR\THIRD-PARTY-NOTICES.txt"
  Delete "$INSTDIR\uninstall.exe"
  RMDir "$INSTDIR"
  DeleteRegKey ${REGROOT} "${UNINSTKEY}"
  DeleteRegKey ${REGROOT} "Software\Microsoft\Windows\CurrentVersion\App Paths\kemicad.exe"
SectionEnd
