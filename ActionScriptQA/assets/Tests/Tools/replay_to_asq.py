#!/usr/bin/env python3
"""Translate Kings Quest AGI adventure replay (.txt) into ActionScriptQA Timed_*.js chapters.

Replay ops (see AGIAdventureReplayTest.cpp):
  m DIR TICKS  - Key(DIR), tick TICKS, Key(0)   AGI dirs: 1N 3E 5S 7W (+diagonals)
  k CODE       - Key(CODE) one tick (32=SPACE)
  t TICKS      - wait TICKS
  c TEXT       - type command + Enter
  a            - Enter
  expect ROOM SCORE
  credits      - end marker

ASQ uses wall-clock delayms + keydown/keyup/text. Toggle-walk on the real game:
  tap DIR to start, wait ticks*MS_PER_TICK, tap DIR again to stop.
"""

from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

# Wall-clock per AGI logic cycle. KQ1 starts with v10/TIME_DELAY=2 → 100 ms
# (see KingsQuest AppProc_Update: cycle_ms = delay * 50). Use 100 for ASQ holds.
MS_PER_TICK = 100
# Minimum press so GetAsyncKeyState is sampled (KQ / GEN).
TAP_HOLD_MS = 100
# Gap before first input after layout (title settle).
TITLE_SETTLE_MS = 2500

DIR_TO_KEY = {
    1: ["UP ARROW"],
    2: ["UP ARROW", "RIGHT ARROW"],  # NE
    3: ["RIGHT ARROW"],
    4: ["DOWN ARROW", "RIGHT ARROW"],  # SE
    5: ["DOWN ARROW"],
    6: ["DOWN ARROW", "LEFT ARROW"],  # SW
    7: ["LEFT ARROW"],
    8: ["UP ARROW", "LEFT ARROW"],  # NW
}

# Chapter cuts: (label, end_line_1based inclusive) — last expect line of chapter.
# Line numbers from kq1_158_points_linux.txt expect list.
DEFAULT_CHAPTERS = [
    ("01_castle_king", 26),      # expect 53 4
    ("02_dagger", 58),           # expect 3 11
    ("03_golden_egg", 70),       # expect 63 19
    ("04_bowl_walnut", 97),      # expect 24 23
    ("05_Leprechaun", 556),      # expect 30 33
    ("06_goat_clover", 1123),    # expect 18 37
    ("07_beanstalk", 1916),      # expect 79 43
    ("08_giant_chest", 2362),    # expect 6 50
    ("09_magic_bowl", 3360),     # expect 40 68
    ("10_pirate_chest", 4646),   # expect 58 85
    ("11_mirror_shield", 6521),  # expect 51 108
    ("12_dragon_stairs", 7349),  # expect 65 123
    ("13_three_fables", 8317),   # expect 77 147
    ("14_throne_ending", 10120), # expect 53 158 + credits
]


def esc_js(s: str) -> str:
    return s.replace("\\", "\\\\").replace('"', '\\"')


def parse_replay(path: Path) -> list[tuple]:
    ops: list[tuple] = []
    for lineno, raw in enumerate(path.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        parts = line.split(None, 1)
        op = parts[0]
        rest = parts[1] if len(parts) > 1 else ""
        if op == "m":
            a, b = map(int, rest.split())
            ops.append((lineno, "m", a, b))
        elif op == "k":
            ops.append((lineno, "k", int(rest.split()[0])))
        elif op == "t":
            ops.append((lineno, "t", int(rest.split()[0])))
        elif op == "a":
            ops.append((lineno, "a"))
        elif op == "c":
            # "c open door" — leading space already stripped by split once
            cmd = rest.strip()
            ops.append((lineno, "c", cmd))
        elif op == "expect":
            room, score = map(int, rest.split()[:2])
            ops.append((lineno, "expect", room, score))
        elif op == "credits":
            ops.append((lineno, "credits"))
        else:
            raise ValueError(f"line {lineno}: unknown op {op!r}")
    return ops


def emit_tap(actions: list[dict], key: str, gap_ms: int, hold_ms: int = TAP_HOLD_MS) -> None:
    actions.append({"type": "keydown", "value": key, "delayms": max(0, gap_ms)})
    actions.append({"type": "keyup", "value": key, "delayms": max(TAP_HOLD_MS, hold_ms)})


def emit_hold_walk(actions: list[dict], direction: int, ticks: int, gap_ms: int) -> None:
    """Match AGIAdventureReplayTest: Key(dir), Tick(n), Key(0) via real hold.key input."""
    keys = DIR_TO_KEY.get(direction)
    if not keys:
        return
    hold_ms = max(TAP_HOLD_MS, ticks * MS_PER_TICK)
    # Press chord
    for i, key in enumerate(keys):
        actions.append(
            {"type": "keydown", "value": key, "delayms": max(0, gap_ms) if i == 0 else 20}
        )
        gap_ms = 0
    # Release after hold (last key carries the walk duration)
    for i, key in enumerate(reversed(keys)):
        actions.append(
            {
                "type": "keyup",
                "value": key,
                "delayms": hold_ms if i == 0 else 20,
            }
        )
        hold_ms = 0


def ops_to_actions(ops: list[tuple], chapter_index: int) -> tuple[list[dict], list[str]]:
    actions: list[dict] = []
    notes: list[str] = []
    pending_gap = TITLE_SETTLE_MS if chapter_index == 0 else 800

    # Real KQ shows several "Press any key" credit pages; replay only has one k 32.
    if chapter_index == 0:
        for _ in range(4):
            emit_tap(actions, "SPACEBAR", pending_gap, hold_ms=150)
            pending_gap = 700
        pending_gap = 500

    for item in ops:
        lineno = item[0]
        op = item[1]
        if op == "t":
            pending_gap += item[2] * MS_PER_TICK
        elif op == "k":
            code = item[2]
            if code == 32:
                # Already cleared titles above for chapter 0; still honor replay spaces.
                if chapter_index != 0:
                    emit_tap(actions, "SPACEBAR", pending_gap)
                    pending_gap = 80
                else:
                    pending_gap = max(pending_gap, 80)
            elif code == 13:
                emit_tap(actions, "ENTER", pending_gap)
                pending_gap = 80
            else:
                notes.append(f"// skipped k {code} at replay L{lineno}")
                pending_gap = 80
        elif op == "a":
            emit_tap(actions, "ENTER", pending_gap)
            pending_gap = 120
        elif op == "c":
            cmd = item[2]
            actions.append({"type": "text", "value": cmd, "delayms": max(pending_gap, 200)})
            emit_tap(actions, "ENTER", 80)
            pending_gap = 200
        elif op == "m":
            emit_hold_walk(actions, item[2], item[3], pending_gap)
            pending_gap = 80
        elif op == "expect":
            notes.append(f"// expect room={item[2]} score={item[3]} (replay L{lineno})")
        elif op == "credits":
            notes.append(f"// credits checkpoint (replay L{lineno})")
    return actions, notes


def format_actions_js(actions: list[dict]) -> str:
    lines = []
    for i, a in enumerate(actions):
        comma = "," if i + 1 < len(actions) else ""
        if a["type"] == "text":
            lines.append(
                f'    {{ type: "text", value: "{esc_js(a["value"])}", delayms: {int(a["delayms"])} }}{comma}'
            )
        else:
            lines.append(
                f'    {{ type: "{a["type"]}", value: "{esc_js(a["value"])}", delayms: {int(a["delayms"])} }}{comma}'
            )
    return "\n".join(lines)


JS_HELPERS = r'''
var __qa_application_ready = {};
var __qa_timeout_ms = 8000;

function WaitWindow(appname, windowtitle, timeoutms)
{
  var outx = { value: 0 };
  var outy = { value: 0 };
  if(timeoutms === "" || timeoutms === null || timeoutms === undefined) timeoutms = __qa_timeout_ms;
  return (Screen_GetPosXY(appname, windowtitle, outx, outy, timeoutms) == 0);
}

function ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh)
{
  var attempt = 0;
  var okgeo = false;
  var okfocus = false;
  var havegeo = ((winw > 0) && (winh > 0));
  var gotx = { value: 0 };
  var goty = { value: 0 };

  for(attempt = 1; attempt <= 5; attempt++)
    {
      if(havegeo)
        {
          okgeo = Screen_SetGeometry(appname, windowtitle, winx, winy, winw, winh);
          if(!okgeo) okgeo = Screen_Resize(appname, windowtitle, winw, winh);
          Screen_SetPosition(appname, windowtitle, winx, winy);
          Sleep(200);
          Screen_SetPosition(appname, windowtitle, winx, winy);
          Sleep(80);
          if(Screen_GetPosXY(appname, windowtitle, gotx, goty, 800) == 0)
            {
              var dx = gotx.value - winx; if(dx < 0) dx = -dx;
              var dy = goty.value - winy; if(dy < 0) dy = -dy;
              okgeo = ((dx <= 12) && (dy <= 12));
            }
           else okgeo = false;
        }
       else okgeo = true;
      okfocus = Screen_SetFocus(appname, windowtitle);
      Sleep(180);
      if(okgeo && okfocus) break;
    }
  Console_Printf("[Tests] Geometry want %d,%d got %d,%d focus=%s\n", winx, winy, gotx.value, goty.value, okfocus ? "ok" : "fail");
  return (okgeo && okfocus);
}

function ScriptBaseName(scriptname)
{
  var base = scriptname;
  var dot = -1;
  if(base == "" || base == null || base == undefined) base = GetNameScript();
  dot = base.indexOf(".");
  if(dot >= 0) base = base.substring(0, dot);
  return base;
}

function EvidenceFileName(scriptname)
{
  return ScriptBaseName(scriptname) + "_" + FileCSV_GetShortDateTime() + ".csv";
}

function EvidenceStart(scriptname)
{
  var root = GetPathScript();
  if(root == null || root == undefined) root = "";
  if(root.length > 0)
    {
      var last = root.charAt(root.length - 1);
      if(last != "\\" && last != "/") root = root + "\\";
    }
  var dir  = root + "evidences";
  var path = dir + "\\" + EvidenceFileName(scriptname);
  MakeDir(dir);
  if(!FileCSV_Create(path)) return false;
  if(!FileCSV_SetHeader("ID", "Description", "Result")) return false;
  if(!FileCSV_Save()) return false;
  return true;
}

function EvidenceAdd(id, description, result)
{
  var idstr = "";
  if(id !== "" && id !== null && id !== undefined) idstr = "" + (id | 0);
  return FileCSV_AddRecord(idstr, description, result);
}

function EvidenceEnd()
{
  FileCSV_Save();
  return FileCSV_Close();
}

function EnsureApplication_kingsquest_exe()
{
  var appname = "kingsquest.exe";
  var apppath = "D:/KingsQuest/kingsquest.exe";
  var windowtitle = "KingsQuest";
  var winx = 100;
  var winy = 69;
  var winw = 640;
  var winh = 400;
  var key = appname;

  if(__qa_application_ready[key])
    return ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh);

  var already = WaitWindow(appname, windowtitle, 2000);
  if(already) Console_Printf("[Tests] Already running: %s\n", windowtitle);

  if(!already)
    {
      if(!ExecApplication(apppath))
        {
          Console_Printf("[Tests] FAIL ExecApplication %s\n", apppath);
          return false;
        }
      if(!WaitWindow(appname, windowtitle, __qa_timeout_ms))
        {
          Console_Printf("[Tests] FAIL window not found: %s\n", windowtitle);
          TerminateAplication(appname);
          return false;
        }
      Console_Printf("[Tests] Started %s\n", apppath);
      Sleep(1200);
    }

  if(!ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh))
    {
      Console_Printf("[Tests] FAIL layout/focus\n");
      return false;
    }
  __qa_application_ready[key] = true;
  Console_Printf("[Tests] Ready: %s / %s\n", appname, windowtitle);
  return true;
}
'''


def render_script(
    script_index: int,
    chapter_name: str,
    actions: list[dict],
    notes: list[str],
    is_first: bool,
) -> str:
    nnn = f"{script_index:03d}"
    actions_js = format_actions_js(actions)
    notes_js = "\n".join(notes) if notes else "// (no expect notes)"
    ensure_block = ""
    if is_first:
        ensure_block = """
function EnsureApplication()
{
  return EnsureApplication_kingsquest_exe();
}
"""
    else:
        # Later chapters still ensure layout/focus on running game.
        ensure_block = """
function EnsureApplication()
{
  return EnsureApplication_kingsquest_exe();
}
"""

    return f'''// ----------------------------------------------------------------------------
// Tests_KQ158{nnn}.js — {chapter_name}
// Auto-generated from kq1_158_points_linux.txt by Tools/replay_to_asq.py
// MS_PER_TICK={MS_PER_TICK} TAP_HOLD_MS={TAP_HOLD_MS}
// Requires KINGSQUEST_RAND_SEED (ASQ F8 sets 42) for deterministic encounters.
// ----------------------------------------------------------------------------
{JS_HELPERS}
{ensure_block}
{notes_js}

function Timed_001()
{{
  var scriptname  = GetNameScript();
  var session     = "Timed_001";
  var appname     = "kingsquest.exe";
  var windowtitle = "KingsQuest";
  var winx = 100;
  var winy = 69;
  var winw = 640;
  var winh = 400;
  var i = 0;
  var stepresult = "PASS";
  var stepdesc = "";
  var evidenceok = EvidenceStart(scriptname);

  Console_Printf("[Tests] Start %s / %s ({esc_js(chapter_name)})\\n", scriptname, session);
  if(evidenceok) EvidenceAdd("", "TraceTests_Load", "SKIP");

  if(!ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh))
    {{
      Console_Printf("[Tests] FAIL layout/focus before %s\\n", session);
      if(evidenceok) EvidenceEnd();
      return;
    }}

  var actions = [
{actions_js}
  ];

  if(evidenceok) FileCSV_SetAutoFlush(false);
  Timer_Reset();
  var targetms = 0;

  for(i = 0; i < actions.length; i++)
    {{
      var waitms = actions[i].delayms;
      if(waitms == null || waitms == undefined) waitms = 0;
      targetms += waitms;
      if(actions[i].type == "keyup")
        {{
          var nowms = Timer_GetMilliSeconds();
          if(targetms < (nowms + waitms)) targetms = nowms + waitms;
        }}
      Timer_WaitUntil(targetms);
      if((actions[i].type != "keyup") && (actions[i].type != "wait"))
        {{
          Screen_SetFocus(appname, windowtitle);
        }}
      stepresult = "PASS";
      stepdesc = actions[i].type;

      if(actions[i].type == "text")
        {{
          stepdesc = "text";
          // agi_cmd.txt → same ">" parser (Keyboard+Character+Enter). ASCII only (no UTF-16).
          Screen_SetFocus(appname, windowtitle);
          var safe = actions[i].value;
          MakeCommand("cmd /c (echo " + safe + ")>agi_cmd.txt");
          MakeCommand("cmd /c (echo " + safe + ")>D:\\\\KingsQuest\\\\agi_cmd.txt");
          Sleep(700);
          Console_Printf("[Tests] Cmd via prompt inject: %s\\n", actions[i].value);
        }}
      else if(actions[i].type == "keydown")
        {{
          stepdesc = "keydown " + actions[i].value;
          InpSim_Key_PressByLiteral(actions[i].value);
          var realms = Timer_GetMilliSeconds();
          Console_Printf("[Tests] KeyDown %s (want=%d real=%d)\\n", actions[i].value, targetms, realms);
        }}
      else if(actions[i].type == "keyup")
        {{
          stepdesc = "keyup " + actions[i].value;
          InpSim_Key_UnPressByLiteral(actions[i].value);
        }}
      else if(actions[i].type == "key")
        {{
          stepdesc = "key " + actions[i].value;
          InpSim_Key_ClickByLiteral(actions[i].value, 30);
        }}

      if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);
    }}

  if(evidenceok) EvidenceEnd();
  Console_Printf("[Tests] End %s / %s\\n", scriptname, session);
}}

function main()
{{
  if(!EnsureApplication_kingsquest_exe()) return;
  Timed_001();
}}
'''


def split_chapters(ops: list[tuple], chapters: list[tuple[str, int]]) -> list[tuple[str, list[tuple]]]:
    result = []
    prev_end = 0
    for name, end_line in chapters:
        chunk = [o for o in ops if prev_end < o[0] <= end_line]
        if chunk:
            result.append((name, chunk))
        prev_end = end_line
    return result


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument(
        "--replay",
        type=Path,
        default=Path(
            r"E:\Projects\EndoraSoft\KingsQuest\Tests\UnitTests_AGI\assets\Replays\kq1_158_points_linux.txt"
        ),
    )
    ap.add_argument(
        "--out",
        type=Path,
        default=Path(r"E:\Projects\GEN_FrameWork\Utilities\ActionScriptQA\assets\Tests\Tests_KQ158"),
    )
    ap.add_argument("--prototype-only", action="store_true", help="Only emit chapter 01")
    ap.add_argument("--ms-per-tick", type=int, default=MS_PER_TICK)
    args = ap.parse_args()

    if args.ms_per_tick != 50:
        # Module-level constant used by emitters; override for calibration runs.
        import sys
        sys.modules[__name__].MS_PER_TICK = args.ms_per_tick  # type: ignore[attr-defined]

    ops = parse_replay(args.replay)
    chapters = split_chapters(ops, DEFAULT_CHAPTERS)
    if args.prototype_only:
        chapters = chapters[:1]

    args.out.mkdir(parents=True, exist_ok=True)
    (args.out / "evidences").mkdir(exist_ok=True)
    (args.out / "graphics").mkdir(exist_ok=True)

    manifest = []
    for idx, (name, chunk) in enumerate(chapters):
        nnn = idx + 1
        actions, notes = ops_to_actions(chunk, idx)
        js = render_script(nnn, name, actions, notes, is_first=(idx == 0))
        out_path = args.out / f"Tests_KQ158{nnn:03d}.js"
        out_path.write_text(js, encoding="utf-8", newline="\n")
        manifest.append(
            {
                "file": out_path.name,
                "chapter": name,
                "actions": len(actions),
                "replay_lines": f"{chunk[0][0]}-{chunk[-1][0]}",
            }
        )
        print(f"wrote {out_path.name}: {len(actions)} actions ({name})")

    (args.out / "manifest.json").write_text(json.dumps(manifest, indent=2), encoding="utf-8")
    print(f"manifest: {len(manifest)} chapters -> {args.out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
