; SPDX-License-Identifier: GPL-2.0-or-later
; Builds the Windows installer from the existing portable package.

#define AppVersion GetEnv("DSO_INSTALLER_VERSION")
#define PackageDir GetEnv("DSO_INSTALLER_PACKAGE_DIR")

[Setup]
AppId={{A16148DA-3960-4991-85F9-1831ED579502}
AppName=DSO-2100 Scope
AppVersion={#AppVersion}
AppPublisher=DSO-2100 Scope
AppPublisherURL=https://github.com/s-e-r-g/dso-2100usb
DefaultDirName={localappdata}\Programs\DSO-2100 Scope
DisableProgramGroupPage=yes
UninstallDisplayIcon={app}\dso2100scope.exe
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0
SetupIconFile=..\src\gui\icons\app.ico
OutputBaseFilename=dso2100scope-windows-setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Files]
Source: "{#PackageDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{autoprograms}\DSO-2100 Scope"; Filename: "{app}\dso2100scope.exe"
