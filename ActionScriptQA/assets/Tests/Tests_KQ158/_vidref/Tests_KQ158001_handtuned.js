// ----------------------------------------------------------------------------
// Tests_KQ158001.js — 01_castle_king
// Auto-generated from kq1_158_points_linux.txt by Tools/replay_to_asq.py
// MS_PER_TICK=100 TAP_HOLD_MS=100
// Requires KINGSQUEST_RAND_SEED (ASQ F8 sets 42) for deterministic encounters.
// ----------------------------------------------------------------------------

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


function EnsureApplication()
{
  return EnsureApplication_kingsquest_exe();
}

// expect room=83 score=0 (replay L4)
// expect room=2 score=1 (replay L17)
// expect room=53 score=4 (replay L26)

function Timed_001()
{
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

  Console_Printf("[Tests] Start %s / %s (01_castle_king)\n", scriptname, session);
  if(evidenceok) EvidenceAdd("", "TraceTests_Load", "SKIP");

  if(!ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh))
    {
      Console_Printf("[Tests] FAIL layout/focus before %s\n", session);
      if(evidenceok) EvidenceEnd();
      return;
    }

  var actions = [
    { type: "keydown", value: "SPACEBAR", delayms: 2500 },
    { type: "keyup", value: "SPACEBAR", delayms: 150 },
    { type: "keydown", value: "SPACEBAR", delayms: 700 },
    { type: "keyup", value: "SPACEBAR", delayms: 150 },
    { type: "keydown", value: "SPACEBAR", delayms: 700 },
    { type: "keyup", value: "SPACEBAR", delayms: 150 },
    { type: "keydown", value: "SPACEBAR", delayms: 700 },
    { type: "keyup", value: "SPACEBAR", delayms: 150 },
    { type: "keydown", value: "DOWN ARROW", delayms: 3800 },
    { type: "keyup", value: "DOWN ARROW", delayms: 3800 },
    { type: "keydown", value: "DOWN ARROW", delayms: 80 },
    { type: "keydown", value: "LEFT ARROW", delayms: 20 },
    { type: "keyup", value: "LEFT ARROW", delayms: 1800 },
    { type: "keyup", value: "DOWN ARROW", delayms: 20 },
    { type: "keydown", value: "LEFT ARROW", delayms: 80 },
    { type: "keyup", value: "LEFT ARROW", delayms: 10000 },
    { type: "keydown", value: "LEFT ARROW", delayms: 80 },
    { type: "keyup", value: "LEFT ARROW", delayms: 3700 },
    // Door hotspot is ~y=122: first open at y=132 says "cannot reach";
    // walk north more, dismiss, then open again → "doors swing open" / score 1.
    { type: "keydown", value: "UP ARROW", delayms: 80 },
    { type: "keyup", value: "UP ARROW", delayms: 2800 },
    { type: "text", value: "open door", delayms: 400 },
    { type: "keydown", value: "ENTER", delayms: 100 },
    { type: "keyup", value: "ENTER", delayms: 120 },
    { type: "keydown", value: "ENTER", delayms: 600 },
    { type: "keyup", value: "ENTER", delayms: 120 },
    { type: "keydown", value: "UP ARROW", delayms: 200 },
    { type: "keyup", value: "UP ARROW", delayms: 1800 },
    { type: "keydown", value: "ENTER", delayms: 300 },
    { type: "keyup", value: "ENTER", delayms: 120 },
    { type: "text", value: "open door", delayms: 400 },
    { type: "keydown", value: "ENTER", delayms: 100 },
    { type: "keyup", value: "ENTER", delayms: 120 },
    { type: "keydown", value: "ENTER", delayms: 800 },
    { type: "keyup", value: "ENTER", delayms: 120 },
    { type: "keydown", value: "UP ARROW", delayms: 200 },
    { type: "keyup", value: "UP ARROW", delayms: 800 },
    { type: "text", value: "open door", delayms: 350 },
    { type: "keydown", value: "ENTER", delayms: 100 },
    { type: "keyup", value: "ENTER", delayms: 120 },
    { type: "keydown", value: "ENTER", delayms: 600 },
    { type: "keyup", value: "ENTER", delayms: 120 },
    { type: "keydown", value: "UP ARROW", delayms: 11120 },
    { type: "keyup", value: "UP ARROW", delayms: 11500 },
    { type: "keydown", value: "UP ARROW", delayms: 80 },
    { type: "keyup", value: "UP ARROW", delayms: 2500 },
    { type: "keydown", value: "LEFT ARROW", delayms: 80 },
    { type: "keyup", value: "LEFT ARROW", delayms: 9000 },
    { type: "keydown", value: "LEFT ARROW", delayms: 80 },
    { type: "keyup", value: "LEFT ARROW", delayms: 6600 },
    { type: "keydown", value: "UP ARROW", delayms: 80 },
    { type: "keyup", value: "UP ARROW", delayms: 1300 },
    { type: "text", value: "bow to king", delayms: 200 },
    { type: "keydown", value: "ENTER", delayms: 80 },
    { type: "keyup", value: "ENTER", delayms: 100 }
  ];

  if(evidenceok) FileCSV_SetAutoFlush(false);
  Timer_Reset();
  var targetms = 0;

  for(i = 0; i < actions.length; i++)
    {
      var waitms = actions[i].delayms;
      if(waitms == null || waitms == undefined) waitms = 0;
      targetms += waitms;
      if(actions[i].type == "keyup")
        {
          var nowms = Timer_GetMilliSeconds();
          if(targetms < (nowms + waitms)) targetms = nowms + waitms;
        }
      Timer_WaitUntil(targetms);
      if((actions[i].type != "keyup") && (actions[i].type != "wait"))
        {
          Screen_SetFocus(appname, windowtitle);
        }
      stepresult = "PASS";
      stepdesc = actions[i].type;

      if(actions[i].type == "text")
        {
          stepdesc = "text";
          // KQ polls agi_cmd.txt in cwd (ASQ cwd when launched via ExecApplication)
          // and injects Keyboard+Character+Enter — bypasses SendInput JustDown races.
          var safe = "";
          var ci;
          for(ci = 0; ci < actions[i].value.length; ci++)
            {
              var ch = actions[i].value.charAt(ci);
              if(ch == "\"" || ch == "&" || ch == "|" || ch == ">" || ch == "<" || ch == "%") continue;
              safe = safe + ch;
            }
          MakeCommand("cmd /c (echo " + safe + ")>agi_cmd.txt");
          MakeCommand("cmd /c (echo " + safe + ")>D:\\KingsQuest\\agi_cmd.txt");
          Sleep(350);
          Console_Printf("[Tests] Type text via agi_cmd (%d chars)\n", actions[i].value.length);
        }
      else if(actions[i].type == "keydown")
        {
          stepdesc = "keydown " + actions[i].value;
          InpSim_Key_PressByLiteral(actions[i].value);
          var realms = Timer_GetMilliSeconds();
          Console_Printf("[Tests] KeyDown %s (want=%d real=%d)\n", actions[i].value, targetms, realms);
        }
      else if(actions[i].type == "keyup")
        {
          stepdesc = "keyup " + actions[i].value;
          InpSim_Key_UnPressByLiteral(actions[i].value);
        }
      else if(actions[i].type == "key")
        {
          stepdesc = "key " + actions[i].value;
          InpSim_Key_ClickByLiteral(actions[i].value, 30);
        }

      if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);
    }

  if(evidenceok) EvidenceEnd();
  Console_Printf("[Tests] End %s / %s\n", scriptname, session);
}

function main()
{
  if(!EnsureApplication_kingsquest_exe()) return;
  Timed_001();
}
