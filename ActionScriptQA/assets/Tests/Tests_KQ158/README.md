# Tests_KQ158 — ActionScriptQA collection for King's Quest 158/158

Keyboard-driven ASQ chapters generated from the verified AGI adventure replay
`EndoraSoft/KingsQuest/Tests/UnitTests_AGI/assets/Replays/kq1_158_points_linux.txt`
(not from the longplay MP4). Saves from the video are intentionally omitted.

## Layout

| File | Chapter |
|------|---------|
| `Tests_KQ158001.js` | Castle → bow to king (score 4) |
| `Tests_KQ158002.js` … `014.js` | Remaining route to 158/158 |
| `manifest.json` | Chapter metadata |
| `Tools/../Tools/replay_to_asq.py` | Regenerator |

## Prerequisites

1. `D:\KingsQuest\kingsquest.exe` (build with `KINGSQUEST_RAND_SEED` support).
2. `actionscriptqa.ini` → `[scriptrecord] outputscript=Tests_KQ158`
3. ASQ build that:
   - Sets `KINGSQUEST_RAND_SEED=42` on F8 if unset
   - Supports `ACTIONSCRIPTQA_AUTORUN=f8`
   - Strips **exactly three** trailing digits for sequenced script folders

## Run (full chain)

```powershell
# From repo:
powershell -NoProfile -File Utilities\ActionScriptQA\assets\Tests\Tests_KQ158\run_kq158.ps1
```

Or manually:

```bat
set ACTIONSCRIPTQA_AUTORUN=f8
set KINGSQUEST_RAND_SEED=42
cd /d E:\Projects\GEN_FrameWork\Utilities\ActionScriptQA
actionscriptqa.exe
```

F8 / AUTORUN=f8 runs `Tests_KQ158001.js` … `014.js` in order without restarting
the game between chapters (`EnsureApplication` reuses the live window).

## Regenerate scripts

```bat
python Utilities\ActionScriptQA\assets\Tests\Tools\replay_to_asq.py
python Utilities\ActionScriptQA\assets\Tests\Tools\replay_to_asq.py --prototype-only
python Utilities\ActionScriptQA\assets\Tests\Tools\replay_to_asq.py --ms-per-tick 45
```

## Notes / risks

- **RNG**: Linux glibc `srand(42)` ≠ MSVC `rand()` sequences. Seed `42` makes
  Windows runs self-consistent; some encounters may still differ from the Linux
  unit-test replay. Retune walks with `--ms-per-tick` or re-capture a Windows replay if needed.
- **Timing**: `m DIR TICKS` becomes toggle-walk taps + `TICKS * MS_PER_TICK` (default 50).
- **Chapter 001** was smoke-validated (title clear, `open door`, `bow to king`, in-game score bar).
- Long chapters (005+) contain thousands of micro-moves; expect multi-hour full runs.
