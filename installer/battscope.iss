#ifndef MyAppVersion
  #define MyAppVersion "1.2.34"
#endif

[Setup]
AppId={{8E9A3F21-4B6C-4D7E-9A12-5C8F0E3B7D41}
AppName=BattScope
AppVersion={#MyAppVersion}
AppVerName=BattScope v{#MyAppVersion}
AppPublisher=BattScope
DefaultDirName={autopf}\BattScope
DefaultGroupName=BattScope
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
WizardStyle=modern
SetupIconFile=..\assets\battscope.ico
UninstallDisplayIcon={app}\BattScope.exe
UninstallDisplayName=BattScope v{#MyAppVersion}
Compression=lzma2/ultra64
SolidCompression=yes
OutputDir=..\dist
OutputBaseFilename=BattScope-Setup-v{#MyAppVersion}
CloseApplications=force
CloseApplicationsFilter=BattScope.exe,battscope-cli.exe
RestartApplications=no

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[CustomMessages]
LaunchAfterInstall=立即启动 BattScope
TaskAutostart=开机自动启动 BattScope（静默驻留托盘）
TaskDesktopIcon=创建桌面快捷方式
DiagnosticsShortcut=BattScope 设备诊断 (Diagnostics)
UninstallShortcut=卸载 BattScope

[Tasks]
Name: "autostart"; Description: "{cm:TaskAutostart}"
Name: "desktopicon"; Description: "{cm:TaskDesktopIcon}"; Flags: unchecked

[InstallDelete]
Type: files; Name: "{app}\battscope-add.exe"
Type: files; Name: "{autoprograms}\BattScope\BattScope 添加设备向导.lnk"

[Files]
Source: "..\build\BattScope.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build\battscope-cli.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "BattScope-Diagnostics.cmd"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build\fonts\AnthropicSerifWebText.ttf"; DestDir: "{app}\fonts"; Flags: ignoreversion skipifsourcedoesntexist

[Icons]
Name: "{autoprograms}\BattScope\BattScope"; Filename: "{app}\BattScope.exe"
Name: "{autoprograms}\BattScope\{cm:DiagnosticsShortcut}"; Filename: "{cmd}"; Parameters: "/d /c .\BattScope-Diagnostics.cmd"; WorkingDir: "{app}"; IconFilename: "{app}\BattScope.exe"
Name: "{autoprograms}\BattScope\{cm:UninstallShortcut}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\BattScope"; Filename: "{app}\BattScope.exe"; Tasks: desktopicon

[Registry]
Root: HKCU; Subkey: "Software\Microsoft\Windows\CurrentVersion\Run"; ValueType: string; ValueName: "BattScope"; ValueData: """{app}\BattScope.exe"" --silent"; Flags: uninsdeletevalue; Tasks: autostart
Root: HKCU; Subkey: "Software\Microsoft\Windows\CurrentVersion\Run"; ValueName: "BattScope"; Flags: deletevalue; Tasks: not autostart

[INI]
Filename: "{userappdata}\BattScope\config.ini"; Section: "General"; Key: "AutostartInitialized"; String: "1"

[Run]
Filename: "{app}\BattScope.exe"; Description: "{cm:LaunchAfterInstall}"; Flags: nowait postinstall skipifsilent
Filename: "{app}\BattScope.exe"; Flags: nowait skipifnotsilent

[Code]
const
  WM_CLOSE_MSG = $0010;

procedure CloseRunningBattScope();
var
  Hwnd: HWND;
  WaitLoop: Integer;
  ResultCode: Integer;
begin
  Hwnd := FindWindowByClassName('BattScopeAppCtrlWnd');
  if Hwnd <> 0 then
    PostMessage(Hwnd, WM_CLOSE_MSG, 0, 0);

  if (Hwnd <> 0) or CheckForMutexes('Local\BattScopeBatteryTraySingleInstance') then
  begin
    for WaitLoop := 1 to 30 do
    begin
      Sleep(100);
      if (FindWindowByClassName('BattScopeAppCtrlWnd') = 0) and
         (not CheckForMutexes('Local\BattScopeBatteryTraySingleInstance')) then
        Break;
      if WaitLoop = 10 then
      begin
        Hwnd := FindWindowByClassName('BattScopeAppCtrlWnd');
        if Hwnd <> 0 then
          PostMessage(Hwnd, WM_CLOSE_MSG, 0, 0);
      end;
    end;

    { Fallback: if a background HID poll delays graceful shutdown, force-close the old process }
    if (FindWindowByClassName('BattScopeAppCtrlWnd') <> 0) or
       CheckForMutexes('Local\BattScopeBatteryTraySingleInstance') then
    begin
      Exec(ExpandConstant('{sys}\taskkill.exe'), '/F /IM BattScope.exe /T', '', SW_HIDE, ewWaitUntilTerminated, ResultCode);
      for WaitLoop := 1 to 20 do
      begin
        Sleep(100);
        if (FindWindowByClassName('BattScopeAppCtrlWnd') = 0) and
           (not CheckForMutexes('Local\BattScopeBatteryTraySingleInstance')) then
          Break;
      end;
    end;
  end;
end;

function InitializeSetup(): Boolean;
begin
  CloseRunningBattScope();
  Result := True;
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
begin
  CloseRunningBattScope();
  Result := '';
end;

function InitializeUninstall(): Boolean;
begin
  CloseRunningBattScope();
  Result := True;
end;

procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
begin
  if CurUninstallStep = usPostUninstall then
  begin
    RegDeleteValue(HKEY_CURRENT_USER, 'Software\Microsoft\Windows\CurrentVersion\Run', 'BattScope');
  end;
end;
