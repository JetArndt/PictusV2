#define ShortName "Pictus V2"
#define LongName "Pictus V2 Image Viewer"

[Setup]
ArchitecturesAllowed=x86 x64
ArchitecturesInstallIn64BitMode=x64
AppName=Pictus V2
AppMutex=Local\Pictus V2 Viewer
AppPublisherURL=https://www.poppeman.se/
AppSupportURL=https://www.poppeman.se/pictus
AppUpdatesURL=https://www.poppeman.se/pictus
AppVerName=Pictus V2
DefaultDirName={pf}\Pictus V2
MinVersion=0.0,5.01
UninstallDisplayIcon={app}\Pictus V2.exe
VersionInfoDescription=Pictus V2 Setup
OutputBaseFilename=PictInst
OutputDir=../../dist/
DisableProgramGroupPage=yes
VersionInfoVersion=1.7.0.0
DisableDirPage=auto

[Languages]
Name: en; MessagesFile: "compiler:Default.isl"; LicenseFile: "license_en.txt"
Name: sv; MessagesFile: "compiler:Languages\Swedish.isl"; LicenseFile: "license_sv.txt"

[CustomMessages]
en.ExplorerIntegration=Show thumbnails in Explorer
sv.ExplorerIntegration=Visa tummnaglar i Utforskaren

[Components]
Name: "integration"; Description: "{cm:ExplorerIntegration}"; Types: full custom

[Files]
Source: "..\x64\release\Pictus V2.exe"; DestDir: "{app}"; Flags: replacesameversion; Check: Is64BitInstallMode
Source: "..\release\Pictus V2.exe"; DestDir: "{app}"; Flags: replacesameversion; Check: not Is64BitInstallMode
Source: "..\x64\release\PictThumbs.dll"; DestDir: "{app}"; Flags: replacesameversion regserver; Check: Is64BitInstallMode; Components: integration
Source: "..\release\PictThumbs.dll"; DestDir: "{app}"; Flags: replacesameversion regserver; Check: not Is64BitInstallMode; Components: integration
Source: "..\..\Readme.txt"; DestDir: "{app}"; Flags: replacesameversion

[Icons]
Name: "{commonprograms}\Pictus V2"; Filename: "{app}\Pictus V2.exe"

[Tasks]
Name: "assoc_bmp"; Description: "{cm:AssocFileExtension,{#ShortName},.bmp}"
Name: "assoc_gif"; Description: "{cm:AssocFileExtension,{#ShortName},.gif}"
Name: "assoc_jpg"; Description: "{cm:AssocFileExtension,{#ShortName},.jpg}"
Name: "assoc_pcx"; Description: "{cm:AssocFileExtension,{#ShortName},.pcx}"
Name: "assoc_png"; Description: "{cm:AssocFileExtension,{#ShortName},.png}"
Name: "assoc_psd"; Description: "{cm:AssocFileExtension,{#ShortName},.psd}"; Flags: unchecked
Name: "assoc_psp"; Description: "{cm:AssocFileExtension,{#ShortName},.psp}"; Flags: unchecked
Name: "assoc_tga"; Description: "{cm:AssocFileExtension,{#ShortName},.tga}"
Name: "assoc_tif"; Description: "{cm:AssocFileExtension,{#ShortName},.tiff}"
Name: "assoc_wbmp"; Description: "{cm:AssocFileExtension,{#ShortName},.wbmp}"
Name: "assoc_webp"; Description: "{cm:AssocFileExtension,{#ShortName},.webp}"
Name: "assoc_xyz"; Description: "{cm:AssocFileExtension,{#ShortName},.xyz}"


[Registry]
Root: HKLM; Subkey: "SOFTWARE\Poppeman"; Flags: uninsdeletekeyifempty
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities"; ValueType: string; ValueName: "ApplicationDescription"; ValueData: "Pictus V2 is a fast, lightweight image viewer."
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities"; ValueType: string; ValueName: "ApplicationName"; ValueData: "{#LongName}"
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".bmp"; ValueData: "PictusV2.BMP"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".gif"; ValueData: "PictusV2.GIF"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".jfif"; ValueData: "PictusV2.JPG"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".jpe"; ValueData: "PictusV2.JPG"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".jpeg"; ValueData: "PictusV2.JPG"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".jpg"; ValueData: "PictusV2.JPG"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".pcx"; ValueData: "PictusV2.PCX"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".png"; ValueData: "PictusV2.PNG"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".psd"; ValueData: "PictusV2.PSD"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".psp"; ValueData: "PictusV2.PSP"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".pspimage"; ValueData: "PictusV2.PSP"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".tga"; ValueData: "PictusV2.TGA"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".tif"; ValueData: "PictusV2.TIF"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".tiff"; ValueData: "PictusV2.TIF"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".wbm"; ValueData: "PictusV2.WBMP"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".wbmp"; ValueData: "PictusV2.WBMP"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".webp"; ValueData: "PictusV2.WEBP"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".xif"; ValueData: "PictusV2.TIF"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Poppeman\Pictus V2\Capabilities\FileAssociations"; ValueType: string; ValueName: ".xyz"; ValueData: "PictusV2.XYZ"; Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\RegisteredApplications"; ValueType: string; ValueName: "Pictus V2 Image Viewer"; ValueData: "SOFTWARE\Poppeman\Pictus V2\Capabilities"; Flags: uninsdeletevalue

Root: HKCR; Subkey: "PictusV2.BMP"; ValueType: string; ValueData: "Bitmap image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.BMP\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.GIF"; ValueType: string; ValueData: "GIF image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.GIF\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.JPG"; ValueType: string; ValueData: "Jpeg image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.JPG\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.PCX"; ValueType: string; ValueData: "PCX image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.PCX\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.PNG"; ValueType: string; ValueData: "PNG image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.PNG\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.PSD"; ValueType: string; ValueData: "Photoshop image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.PSD\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.PSP"; ValueType: string; ValueData: "Paint Shop Pro image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.PSP\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.TGA"; ValueType: string; ValueData: "Targa TGA image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.TGA\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.TIF"; ValueType: string; ValueData: "TIFF image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.TIF\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.WBMP"; ValueType: string; ValueData: "Wireless bitmap image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.WBMP\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.WEBP"; ValueType: string; ValueData: "Wireless bitmap image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.WEBP\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.XYZ"; ValueType: string; ValueData: "XYZ image"; Flags: uninsdeletekey
Root: HKCR; Subkey: "PictusV2.XYZ\shell\open\command"; ValueType: string; ValueData: """{app}\Pictus V2.exe"" ""%1"""; Flags: uninsdeletekey

Root: HKCR; Subkey: ".bmp"; ValueType: String; ValueData: "PictusV2.BMP"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_bmp
Root: HKCR; Subkey: ".gif"; ValueType: String; ValueData: "PictusV2.GIF"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_gif
Root: HKCR; Subkey: ".jfif"; ValueType: String; ValueData: "PictusV2.JPG"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_jpg
Root: HKCR; Subkey: ".jpe"; ValueType: String; ValueData: "PictusV2.JPG"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_jpg
Root: HKCR; Subkey: ".jpeg"; ValueType: String; ValueData: "PictusV2.JPG"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_jpg
Root: HKCR; Subkey: ".jpg"; ValueType: String; ValueData: "PictusV2.JPG"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_jpg
Root: HKCR; Subkey: ".pcx"; ValueType: String; ValueData: "PictusV2.PCX"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_pcx
Root: HKCR; Subkey: ".png"; ValueType: String; ValueData: "PictusV2.PNG"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_png
Root: HKCR; Subkey: ".psd"; ValueType: String; ValueData: "PictusV2.PSD"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_psd
Root: HKCR; Subkey: ".psp"; ValueType: String; ValueData: "PictusV2.PSP"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_psp
Root: HKCR; Subkey: ".pspimage"; ValueType: String; ValueData: "PictusV2.PSP"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_psp
Root: HKCR; Subkey: ".tga"; ValueType: String; ValueData: "PictusV2.TGA"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_tga
Root: HKCR; Subkey: ".tif"; ValueType: String; ValueData: "PictusV2.TIF"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_tif
Root: HKCR; Subkey: ".tiff"; ValueType: String; ValueData: "PictusV2.TIF"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_tif
Root: HKCR; Subkey: ".wbm"; ValueType: String; ValueData: "PictusV2.WBMP"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_wbmp
Root: HKCR; Subkey: ".wbmp"; ValueType: String; ValueData: "PictusV2.WBMP"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_wbmp
Root: HKCR; Subkey: ".webp"; ValueType: String; ValueData: "PictusV2.WEBP"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_webp
Root: HKCR; Subkey: ".xif"; ValueType: String; ValueData: "PictusV2.TIF"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_tif
Root: HKCR; Subkey: ".xyz"; ValueType: String; ValueData: "PictusV2.XYZ"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: assoc_xyz

