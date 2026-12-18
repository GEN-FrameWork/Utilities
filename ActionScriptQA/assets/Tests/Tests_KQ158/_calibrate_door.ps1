# Calibrate castle door approach. Usage:
#   powershell -File _calibrate_door.ps1
$ErrorActionPreference = "Stop"
$caldir = Join-Path $PSScriptRoot "_vidref\cal"
New-Item -ItemType Directory -Force -Path $caldir | Out-Null

Add-Type @"
using System;
using System.Runtime.InteropServices;
using System.Threading;
public class CalK {
  [DllImport("user32.dll")] public static extern void keybd_event(byte bVk, byte bScan, uint dwFlags, UIntPtr dwExtraInfo);
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr hWnd);
  [DllImport("user32.dll")] public static extern bool SetWindowPos(IntPtr hWnd, IntPtr hAfter, int X, int Y, int cx, int cy, uint uFlags);
  [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr hWnd, int nCmdShow);
  public const byte VK_LEFT=0x25; public const byte VK_UP=0x26; public const byte VK_DOWN=0x28;
  public const byte VK_RETURN=0x0D; public const byte VK_SPACE=0x20;
  public const uint KEYUP=0x0002;
  public static void Hold(byte vk, int ms) {
    keybd_event(vk, 0, 0, UIntPtr.Zero);
    Thread.Sleep(ms);
    keybd_event(vk, 0, KEYUP, UIntPtr.Zero);
  }
  public static void Tap(byte vk) {
    keybd_event(vk, 0, 0, UIntPtr.Zero);
    Thread.Sleep(50);
    keybd_event(vk, 0, KEYUP, UIntPtr.Zero);
  }
}
"@
Add-Type -AssemblyName System.Drawing,System.Windows.Forms

function Focus-KQ {
  $p = Get-Process kingsquest | Select-Object -First 1
  $h = $p.MainWindowHandle
  [void][CalK]::ShowWindow($h, 9)
  [void][CalK]::SetWindowPos($h, [IntPtr]::Zero, 40, 40, 640, 400, 0x0040)
  [void][CalK]::SetForegroundWindow($h)
  Start-Sleep -Milliseconds 200
  return $h
}

function Shot([string]$name) {
  $bmp = New-Object Drawing.Bitmap 640, 400
  $g = [Drawing.Graphics]::FromImage($bmp)
  $g.CopyFromScreen(40, 40, 0, 0, $bmp.Size)
  $bmp.Save((Join-Path $caldir "$name.png"), [Drawing.Imaging.ImageFormat]::Png)
  $g.Dispose(); $bmp.Dispose()
}

Stop-Process -Name kingsquest,actionscriptqa -Force -ErrorAction SilentlyContinue
Start-Sleep -Seconds 1
$env:KINGSQUEST_RAND_SEED = "42"
$env:KINGSQUEST_HOLD_KEY = "1"
Start-Process "D:\KingsQuest\kingsquest.exe" -WorkingDirectory "D:\KingsQuest" | Out-Null
Start-Sleep -Seconds 2

$h = Focus-KQ
1..8 | ForEach-Object { [CalK]::Tap([CalK]::VK_SPACE); Start-Sleep -Milliseconds 650 }
Start-Sleep -Milliseconds 700
Shot "10_spawn"

Focus-KQ | Out-Null
[CalK]::Hold([CalK]::VK_DOWN, 350)
Start-Sleep -Milliseconds 250
Shot "11_down350"

Focus-KQ | Out-Null
[CalK]::Hold([CalK]::VK_LEFT, 2300)
Start-Sleep -Milliseconds 350
Shot "12_left2300"

Focus-KQ | Out-Null
[System.Windows.Forms.SendKeys]::SendWait("open door")
Start-Sleep -Milliseconds 200
[CalK]::Tap([CalK]::VK_RETURN)
Start-Sleep -Milliseconds 1000
Shot "13_after_open"

# If failed, inch and retry twice
for ($i=1; $i -le 3; $i++) {
  Focus-KQ | Out-Null
  [CalK]::Tap([CalK]::VK_RETURN)
  Start-Sleep -Milliseconds 300
  [CalK]::Hold([CalK]::VK_LEFT, 200)
  Start-Sleep -Milliseconds 200
  [System.Windows.Forms.SendKeys]::SendWait("open door")
  Start-Sleep -Milliseconds 150
  [CalK]::Tap([CalK]::VK_RETURN)
  Start-Sleep -Milliseconds 900
  Shot ("14_retry{0}" -f $i)
}

Write-Host "Done. Frames in $caldir"
