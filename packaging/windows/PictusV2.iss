#define MyAppName "Pictus V2"
#define MyAppVersion "1.7.0"
#define MyAppPublisher "Pictus V2 contributors"
#define MyAppURL "https://github.com/JetArndt/PictusV2"
#define MyAppExeName "Pictus V2.exe"

[Setup]
AppId={{3F6B8D58-6A0D-4E3C-9F0A-7A3B2E5C8D91}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppVerName={#MyAppName} {#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}/issues
AppUpdatesURL={#MyAppURL}/releases
DefaultDirName={autopf}\Pictus V2
DefaultGroupName=Pictus V2
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0
OutputDir=..\..\releases
OutputBaseFilename=PictusV2-{#MyAppVersion}-Setup
SetupIconFile=..\..\source\Pictus\Res\icon_app1.ico
UninstallDisplayIcon={app}\{#MyAppExeName}
Compression=lzma2/ultra64
SolidCompression=yes
WizardStyle=modern
VersionInfoDescription=Pictus V2 Setup
VersionInfoVersion=1.7.0.0
LicenseFile=..\..\source\Pictus\license_en.txt
SetupLogging=yes
CloseApplications=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "swedish"; MessagesFile: "compiler:Languages\Swedish.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
Source: "..\..\releases\Pictus V2.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\..\Readme.md"; DestDir: "{app}"; DestName: "README.md"; Flags: ignoreversion
Source: "..\..\source\Pictus\license_en.txt"; DestDir: "{app}"; DestName: "LICENSE.txt"; Flags: ignoreversion

[Icons]
Name: "{autoprograms}\Pictus V2"; Filename: "{app}\{#MyAppExeName}"
Name: "{autodesktop}\Pictus V2"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Parameters: "--register-defaults"; Flags: runhidden waituntilterminated; StatusMsg: "Registering Pictus V2 as a photo app..."
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,Pictus V2}"; Flags: nowait postinstall skipifsilent
Filename: "{app}\{#MyAppExeName}"; Parameters: "--open-default-settings"; Description: "Open Windows Default Apps settings to choose Pictus V2 as your photo viewer"; Flags: postinstall shellexec skipifsilent nowait

[UninstallRun]
Filename: "{app}\{#MyAppExeName}"; Parameters: "--unregister-defaults"; Flags: runhidden waituntilterminated; RunOnceId: "UnregisterPictusV2"
