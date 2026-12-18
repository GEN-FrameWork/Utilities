# Walk the FirstAudience route; screenshot after each leg. Look for room-2 lions.
param([int]$MsPerTick = 30)
$ErrorActionPreference = "Stop"
$caldir = Join-Path $PSScriptRoot "_vidref\cal_room2"
New-Item -ItemType Directory -Force -Path $caldir | Out-Null
Remove-Item "$caldir\*.png" -Force -ErrorAction SilentlyContinue

Add-Type @"
using System; using System.Runtime.InteropServices; using System.Threading;
public class CalR {
  [DllImport("user32.dll")] public static extern void keybd_event(byte bVk, byte bScan, uint dwFlags, UIntPtr dwExtraInfo);
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr hWnd);
  [DllImport("user32.dll")] public static extern bool SetWindowPos(IntPtr hWnd, IntPtr hAfter, int X, int Y, int cx, int cy, uint uFlags);
  [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr hWnd, int nCmdShow);
  public const byte VK_LEFT=0x25, VK_UP=0x26, VK_DOWN=0x28, VK_SPACE=0x20, VK_RETURN=0x0D;
  public const uint KEYUP=0x0002;
  public static void Hold(byte vk, int ms) {
    keybd_event(vk, 0, 0, UIntPtr.Zero); Thread.Sleep(ms); keybd_event(vk, 0, KEYUP, UIntPtr.Zero);
  }
  public static void Hold2(byte a, byte b, int ms) {
    keybd_event(a, 0, 0, UIntPtr.Zero); keybd_event(b, 0, 0, UIntPtr.Zero);
    Thread.Sleep(ms);
    keybd_event(b, 0, KEYUP, UIntPtr.Zero); keybd_event(a, 0, KEYUP, UIntPtr.Zero);
  }
  public static void Tap(byte vk) {
    keybd_event(vk, 0, 0, UIntPtr.Zero); Thread.Sleep(50); keybd_event(vk, 0, KEYUP, UIntPtr.Zero);
  }
}
"@
Add-Type -AssemblyName System.Drawing,System.Windows.Forms

function Focus-KQ {
  $h = (Get-Process kingsquest | Select-Object -First 1).MainWindowHandle
  [void][CalR]::ShowWindow($h, 9)
  [void][CalR]::SetWindowPos($h, [IntPtr]::Zero, 40, 40, 640, 400, 0x0040)
  [void][CalR]::SetForegroundWindow($h)
  Start-Sleep -Milliseconds 180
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
Set-Content -Path "D:\KingsQuest\hold.key" -Value "1" -NoNewline
Set-Content -Path "E:\Projects\GEN_FrameWork\Utilities\ActionScriptQA\hold.key" -Value "1" -NoNewline
$env:KINGSQUEST_RAND_SEED = "42"
$env:KINGSQUEST_HOLD_KEY = "1"
Start-Process "D:\KingsQuest\kingsquest.exe" -WorkingDirectory "D:\KingsQuest" | Out-Null
Start-Sleep -Seconds 2
Focus-KQ | Out-Null
1..8 | ForEach-Object { [CalR]::Tap([CalR]::VK_SPACE); Start-Sleep -Milliseconds 650 }
Start-Sleep -Milliseconds 800
Shot "00_spawn"
Write-Host "MsPerTick=$MsPerTick"

Focus-KQ | Out-Null
[CalR]::Hold([CalR]::VK_DOWN, 38 * $MsPerTick)
Start-Sleep -Milliseconds 250
Shot "01_south38"

Focus-KQ | Out-Null
[CalR]::Hold2([CalR]::VK_DOWN, [CalR]::VK_LEFT, 18 * $MsPerTick)
Start-Sleep -Milliseconds 250
Shot "02_sw18"

Focus-KQ | Out-Null
[CalR]::Hold([CalR]::VK_LEFT, 100 * $MsPerTick)
Start-Sleep -Milliseconds 250
Shot "03_west100"

Focus-KQ | Out-Null
[CalR]::Hold([CalR]::VK_LEFT, 37 * $MsPerTick)
Start-Sleep -Milliseconds 250
Shot "04_west37"

Focus-KQ | Out-Null
[CalR]::Hold([CalR]::VK_UP, 24 * $MsPerTick)
Start-Sleep -Milliseconds 250
Shot "05_north24"

Focus-KQ | Out-Null
[System.Windows.Forms.SendKeys]::SendWait("open door")
Start-Sleep -Milliseconds 150
[CalR]::Tap([CalR]::VK_RETURN)
Start-Sleep -Milliseconds 1000
Shot "06_opendoor"

Write-Host "Frames in $caldir"
