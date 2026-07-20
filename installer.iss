; =============================================================================
; VenomX — Inno Setup Installer Script
; =============================================================================
; This script creates a professional Windows installer (VenomX_Setup.exe)
; that the student can share with anyone. The installer:
;   - Copies VenomX.exe and assets to Program Files
;   - Creates Start Menu and Desktop shortcuts
;   - Includes an Uninstaller
;   - Uses LZMA2 compression for a small installer size
;
; HOW TO COMPILE THIS INTO AN INSTALLER:
;   1. Download and install Inno Setup from https://jrsoftware.org/isinfo.php
;   2. Open this file (installer.iss) in the Inno Setup Compiler
;   3. Click "Compile" (or press Ctrl+F9)
;   4. The output will be: Output/VenomX_Setup.exe
;
;   OR from command line (if iscc.exe is in your PATH):
;      iscc installer.iss
;
; PREREQUISITES:
;   - You must run package.bat FIRST to create the VenomX_Release/ folder
;   - Place an icon file at assets/icon.ico (or the installer will use default)
;
; NOTE: The student must supply their own icon.ico file!
;   - Create one at https://convertico.com or https://favicon.io
;   - Place it at: assets/icon.ico
; =============================================================================

[Setup]
; Unique application ID — DO NOT change this after first release!
; Generate a new GUID at https://www.guidgenerator.com if forking this project
AppId={{B7E3F1A2-4C5D-6E7F-8A9B-0C1D2E3F4A5B}

; Application metadata
AppName=VenomX
AppVersion=1.0
AppPublisher=B.Tech IT Student Project
AppPublisherURL=https://github.com/
AppSupportURL=https://github.com/

; Installation directory (default: C:\Program Files\VenomX)
DefaultDirName={autopf}\VenomX
DefaultGroupName=VenomX

; Output settings
OutputDir=Output
OutputBaseFilename=VenomX_Setup

; Compression — LZMA2 gives excellent compression for game assets
Compression=lzma2/ultra
SolidCompression=yes

; Icon — PLACEHOLDER: Student must provide assets/icon.ico
; If the file doesn't exist, comment out the next line
; SetupIconFile=assets\icon.ico

; Require admin rights for Program Files installation
PrivilegesRequired=admin

; Minimum Windows version
MinVersion=10.0

; 64-bit only
ArchitecturesInstallIn64BitMode=x64compatible

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

; =============================================================================
; Tasks — Optional installation choices shown to the user
; =============================================================================
[Tasks]
; Ask the user if they want a Desktop shortcut
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"

; =============================================================================
; Files — What files to include in the installer
; =============================================================================
[Files]
; The main executable
Source: "VenomX_Release\VenomX.exe"; DestDir: "{app}"; Flags: ignoreversion

; All assets (sounds, fonts, etc.) — recursively copy the entire folder
Source: "VenomX_Release\assets\*"; DestDir: "{app}\assets"; Flags: ignoreversion recursesubdirs createallsubdirs

; README file
Source: "VenomX_Release\README.txt"; DestDir: "{app}"; Flags: ignoreversion

; =============================================================================
; Icons — Start Menu and Desktop shortcuts
; =============================================================================
[Icons]
; Start Menu shortcut
Name: "{group}\VenomX"; Filename: "{app}\VenomX.exe"

; Start Menu uninstall shortcut
Name: "{group}\Uninstall VenomX"; Filename: "{uninstallexe}"

; Desktop shortcut (only if the user checked the box)
Name: "{autodesktop}\VenomX"; Filename: "{app}\VenomX.exe"; Tasks: desktopicon

; =============================================================================
; Run — Offer to launch the game after installation
; =============================================================================
[Run]
Filename: "{app}\VenomX.exe"; Description: "Launch VenomX"; Flags: nowait postinstall skipifsilent
