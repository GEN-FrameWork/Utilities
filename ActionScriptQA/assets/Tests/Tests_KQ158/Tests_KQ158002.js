// ----------------------------------------------------------------------------
// TEMP ONLY — faster script iteration (not the real chapter 02_dagger).
// F8 only loads NameNNN.js, so this is numbered 002 while we tune the throne path.
// Workflow: leave KingsQuest alive at score1/room55 → park 001 aside → F8 runs only
// this file → fix walks here → when solid, merge into 001 and restore real 002 from
// _stash_other_chapters. Does not modify ActionScriptQA.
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
  if(already) Console_Printf("[Tests] RESUME attach: %s (do not restart)\n", windowtitle);

  if(!already)
    {
      Console_Printf("[Tests] FAIL resume: KingsQuest not running at checkpoint. Run 001 first.\n");
      return false;
    }

  if(!ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh))
    {
      Console_Printf("[Tests] FAIL layout/focus\n");
      return false;
    }
  __qa_application_ready[key] = true;
  Console_Printf("[Tests] Ready resume: %s / %s\n", appname, windowtitle);
  return true;
}

function Timed_001_resume()
{
  var scriptname  = GetNameScript();
  var session     = "Timed_001_resume";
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

  Console_Printf("[Tests] Start %s / %s (TEMP throne from room55)\n", scriptname, session);
  if(evidenceok) EvidenceAdd("", "TraceTests_Load", "SKIP");

  if(!ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh))
    {
      Console_Printf("[Tests] FAIL layout/focus before %s\n", session);
      if(evidenceok) EvidenceEnd();
      return;
    }

  // From room55 → throne. Clear dialogs first; stay on carpet (x~75) before west.
  var actions = [
    { type: "keydown", value: "ENTER", delayms: 300 },
    { type: "keyup", value: "ENTER", delayms: 200 },
    { type: "keydown", value: "ENTER", delayms: 400 },
    { type: "keyup", value: "ENTER", delayms: 200 },
    { type: "keydown", value: "ENTER", delayms: 400 },
    { type: "keyup", value: "ENTER", delayms: 300 },
    // Recenter on carpet if drifted west
    { type: "keydown", value: "RIGHT ARROW", delayms: 200 },
    { type: "keyup", value: "RIGHT ARROW", delayms: 4000 },
    // North up hallway (split holds so a stuck dialog cannot eat the whole budget)
    { type: "keydown", value: "UP ARROW", delayms: 200 },
    { type: "keyup", value: "UP ARROW", delayms: 4000 },
    { type: "keydown", value: "ENTER", delayms: 200 },
    { type: "keyup", value: "ENTER", delayms: 150 },
    { type: "keydown", value: "UP ARROW", delayms: 80 },
    { type: "keyup", value: "UP ARROW", delayms: 4000 },
    { type: "keydown", value: "ENTER", delayms: 200 },
    { type: "keyup", value: "ENTER", delayms: 150 },
    { type: "keydown", value: "UP ARROW", delayms: 80 },
    { type: "keyup", value: "UP ARROW", delayms: 4000 },
    { type: "keydown", value: "UP ARROW", delayms: 80 },
    { type: "keyup", value: "UP ARROW", delayms: 2500 },
    { type: "keydown", value: "LEFT ARROW", delayms: 80 },
    { type: "keyup", value: "LEFT ARROW", delayms: 9000 },
    { type: "keydown", value: "LEFT ARROW", delayms: 80 },
    { type: "keyup", value: "LEFT ARROW", delayms: 6600 },
    { type: "keydown", value: "UP ARROW", delayms: 80 },
    { type: "keyup", value: "UP ARROW", delayms: 1300 },
    { type: "keydown", value: "ENTER", delayms: 200 },
    { type: "keyup", value: "ENTER", delayms: 150 },
    { type: "text", value: "bow to king", delayms: 300 },
    { type: "keydown", value: "ENTER", delayms: 1500 },
    { type: "keyup", value: "ENTER", delayms: 200 },
    { type: "text", value: "talk to king", delayms: 400 },
    { type: "keydown", value: "SPACEBAR", delayms: 2000 },
    { type: "keyup", value: "SPACEBAR", delayms: 150 },
    { type: "keydown", value: "SPACEBAR", delayms: 800 },
    { type: "keyup", value: "SPACEBAR", delayms: 150 }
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
          Screen_SetFocus(appname, windowtitle);
          var safe = actions[i].value;
          MakeCommand("cmd /c (echo " + safe + ")>agi_cmd.txt");
          MakeCommand("cmd /c (echo " + safe + ")>D:\\KingsQuest\\agi_cmd.txt");
          Sleep(400);
          var after = Timer_GetMilliSeconds();
          if(targetms < after) targetms = after;
          Console_Printf("[Tests] Cmd via prompt inject: %s\n", actions[i].value);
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
  Timed_001_resume();
}
