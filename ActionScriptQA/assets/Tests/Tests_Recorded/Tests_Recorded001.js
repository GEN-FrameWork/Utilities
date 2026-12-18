// ----------------------------------------------------------------------------
// Capture script _ ActionScriptQA recorder (F1 standard / F2 timed / F3 save)
// Sequence file: E:/Projects/GEN_FrameWork/Utilities/ActionScriptQA/assets/Tests/Tests_Recorded/Tests_Recorded001.js  (folder = capture prefix without NNN)
// Evidence CSV: evidences/<GetNameScript()>_<datetime>.csv
// Layout: assets/Tests/<prefix>/{graphics,evidences}/ + <prefix>NNN.js
// F1: Recorded_NNN(). F2: Timed_NNN() with delayms + Sleep. F5 click-zone, F6 wait-zone.
// First script of sequence: EnsureApplication_<app>() launches/positions the app.
// ----------------------------------------------------------------------------

var __qa_application_ready = {};
// Global timeout (ms) for Screen_GetPosXY / WaitWindow / bitmap waits.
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
          // Resize then ALWAYS force outer position (resize paths can leave a stale placement).
          okgeo = Screen_SetGeometry(appname, windowtitle, winx, winy, winw, winh);
          if(!okgeo)
            {
              okgeo = Screen_Resize(appname, windowtitle, winw, winh);
            }
          Screen_SetPosition(appname, windowtitle, winx, winy);
          Sleep(200);
          Screen_SetPosition(appname, windowtitle, winx, winy);
          Sleep(80);
          if(Screen_GetPosXY(appname, windowtitle, gotx, goty, 800) == 0)
            {
              var dx = gotx.value - winx; if(dx < 0) dx = -dx;
              var dy = goty.value - winy; if(dy < 0) dy = -dy;
              okgeo = ((dx <= 12) && (dy <= 12));
              if(!okgeo)
                {
                  Screen_SetPosition(appname, windowtitle, winx, winy);
                  Sleep(120);
                  if(Screen_GetPosXY(appname, windowtitle, gotx, goty, 500) == 0)
                    {
                      dx = gotx.value - winx; if(dx < 0) dx = -dx;
                      dy = goty.value - winy; if(dy < 0) dy = -dy;
                      okgeo = ((dx <= 12) && (dy <= 12));
                    }
                   else okgeo = false;
                }
            }
           else okgeo = false;
        }
       else okgeo = true;
      okfocus = Screen_SetFocus(appname, windowtitle);
      Sleep(180);
      if(okgeo && okfocus) break;
      Console_Printf("[Tests] layout retry %d focus=%s geo=%s (want %d,%d got %d,%d)\n", attempt, okfocus ? "ok" : "fail", okgeo ? "ok" : "fail", winx, winy, gotx.value, goty.value);
    }

  if(havegeo) Console_Printf("[Tests] Geometry pos %d,%d client %dx%d (got %d,%d)\n", winx, winy, winw, winh, gotx.value, goty.value);
  Console_Printf("[Tests] Focus %s\n", okfocus ? "ok" : "fail");
  return (okgeo && okfocus);
}

function ScriptBaseName(scriptname)
{
  var base = scriptname;
  var dot  = -1;
  if(base == "" || base == null || base == undefined) base = GetNameScript();
  dot = base.indexOf(".");
  if(dot >= 0) base = base.substring(0, dot);
  return base;
}

function ListTestFileName(scriptname)
{
  return ScriptBaseName(scriptname) + "_ListTest.json";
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
  var appname     = "kingsquest.exe";
  var apppath     = "D:/KingsQuest/kingsquest.exe";
  var windowtitle     = "KingsQuest";
  var winx        = 100;
  var winy        = 69;
  var winw        = 640;
  var winh        = 400;
  var key         = appname;

  // Already prepared in this script run: restore geometry + focus.
  if(__qa_application_ready[key])
    {
      return ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh);
    }

  var already = WaitWindow(appname, windowtitle, 2000);
  if(already)
    {
      Console_Printf("[Tests] Already running: %s / %s\n", appname, windowtitle);
    }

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
      Console_Printf("[Tests] FAIL layout/focus for %s / %s\n", appname, windowtitle);
      return false;
    }
  __qa_application_ready[key] = true;
  Console_Printf("[Tests] Ready: %s / %s\n", appname, windowtitle);
  return true;
}

function Timed_001()
{
  var scriptname  = GetNameScript();
  var session     = "Timed_001";
  var appname     = "kingsquest.exe";
  var apppath     = "D:/KingsQuest/kingsquest.exe";
  var windowtitle     = "KingsQuest";
  var winx        = 100;
  var winy        = 69;
  var winw        = 640;
  var winh        = 400;
  var outx = { value: 0 };
  var outy = { value: 0 };
  var i = 0;
  var status = 1;
  var stepresult = "PASS";
  var stepdesc = "";
  var catalogpath = "";
  var listloaded = false;

  Console_Printf("[Tests] Start %s / %s\n", scriptname, session);

  var evidenceok = EvidenceStart(scriptname);
  if(!evidenceok)
    {
      Console_Printf("[Tests] WARN EvidenceStart/FileCSV _ continuing without CSV\n");
    }
   else
    {
      Console_Printf("[Tests] Evidence CSV %s\n", FileCSV_GetPath());
    }

  catalogpath = GetPathScript() + ListTestFileName(scriptname);
  if(IsItExists(catalogpath))
    {
      if(TraceTests_Load(catalogpath))
        {
          listloaded = true;
          if(evidenceok) EvidenceAdd("", "TraceTests_Load", "PASS");
          Console_Printf("[Tests] ListTest loaded %s\n", catalogpath);
        }
       else
        {
          if(evidenceok) EvidenceAdd("", "TraceTests_Load", "FAIL");
          Console_Printf("[Tests] FAIL TraceTests_Load %s\n", catalogpath);
        }
    }
   else
    {
      if(evidenceok) EvidenceAdd("", "TraceTests_Load", "SKIP");
      Console_Printf("[Tests] ListTest not found (optional) %s\n", catalogpath);
    }

  // Application is started/focused from main() via EnsureApplication_<app>() before this test.
  if(!ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh))
    {
      Console_Printf("[Tests] FAIL layout/focus before %s\n", session);
      if(listloaded) TraceTests_DeleteAll();
      if(evidenceok) EvidenceEnd();
      return;
    }
  // Tighter match reduces false positives on small placeholder / icon crops.
  Screen_SetBmpFindCFG(8, 25);

  var actions = [
    { type: "keydown", value: "SPACEBAR", delayms: 4231 },
    { type: "keyup", value: "SPACEBAR", delayms: 125 },
    { type: "keydown", value: "DOWN ARROW", delayms: 2340 },
    { type: "keyup", value: "DOWN ARROW", delayms: 94 },
    { type: "keydown", value: "RIGHT ARROW", delayms: 649 },
    { type: "keyup", value: "RIGHT ARROW", delayms: 141 },
    { type: "keydown", value: "DOWN ARROW", delayms: 448 },
    { type: "keyup", value: "DOWN ARROW", delayms: 125 },
    { type: "keydown", value: "LEFT ARROW", delayms: 2799 },
    { type: "keyup", value: "LEFT ARROW", delayms: 156 },
    { type: "keydown", value: "DOWN ARROW", delayms: 448 },
    { type: "keyup", value: "DOWN ARROW", delayms: 156 },
    { type: "keydown", value: "LEFT ARROW", delayms: 471 },
    { type: "keyup", value: "LEFT ARROW", delayms: 203 },
    { type: "keydown", value: "DOWN ARROW", delayms: 656 },
    { type: "keyup", value: "DOWN ARROW", delayms: 141 },
    { type: "keydown", value: "LEFT ARROW", delayms: 824 },
    { type: "keyup", value: "LEFT ARROW", delayms: 141 },
    { type: "keydown", value: "LEFT ARROW", delayms: 10720 },
    { type: "keyup", value: "LEFT ARROW", delayms: 78 }
  ];

  if(evidenceok) FileCSV_SetAutoFlush(false);
  Timer_Reset();
  var targetms = 0;

  for(i = 0; i < actions.length; i++)
    {
      var waitms = actions[i].delayms;
      if(waitms == null || waitms == undefined) waitms = 0;
      targetms += waitms;
      // Never collapse keyup onto keydown when the absolute schedule is late —
      // zero-length holds are invisible to GetAsyncKeyState (KQ title / walks).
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

      if(actions[i].type == "move")
        {
          stepdesc = "move";
          var layoutwinx = { value: 0 };
          var layoutwiny = { value: 0 };
          if(Screen_GetPosXY(appname, windowtitle, layoutwinx, layoutwiny, __qa_timeout_ms) == 0)
            {
              InpSim_Mouse_SetPos(layoutwinx.value + actions[i].x, layoutwiny.value + actions[i].y);
              Console_Printf("[Tests] Move to %d,%d\n", layoutwinx.value + actions[i].x, layoutwiny.value + actions[i].y);
            }
           else
            {
              stepresult = "FAIL";
              Console_Printf("[Tests] FAIL move (window pos)\n");
            }
        }
      else if(actions[i].type == "click")
        {
          var foundby = "bmp";
          outx = { value: 0 };
          outy = { value: 0 };
          stepdesc = "click " + actions[i].bmp;
          status = Screen_GetPosXY(appname, windowtitle, actions[i].bmp, outx, outy, __qa_timeout_ms);
          var layoutwinx = { value: 0 };
          var layoutwiny = { value: 0 };
          var havewin = (Screen_GetPosXY(appname, windowtitle, layoutwinx, layoutwiny, __qa_timeout_ms) == 0);
          // Reject false-positive bitmap hits far from the recorded layout anchor.
          if((status == 0) && havewin)
            {
              var expx = layoutwinx.value + actions[i].x;
              var expy = layoutwiny.value + actions[i].y;
              var dx = outx.value - expx;
              var dy = outy.value - expy;
              if(dx < 0) dx = -dx;
              if(dy < 0) dy = -dy;
              if((dx > 120) || (dy > 120))
                {
                  Console_Printf("[Tests] WARN %s bmp hit far from layout (dx=%d dy=%d at %d,%d) - using layout %d,%d\n",
                                actions[i].bmp, dx, dy, outx.value, outy.value, expx, expy);
                  outx.value = expx;
                  outy.value = expy;
                  foundby = "layout-sanity";
                }
            }
          if(status != 0)
            {
              if(havewin)
                {
                  outx.value = layoutwinx.value + actions[i].x;
                  outy.value = layoutwiny.value + actions[i].y;
                  status = 0;
                  foundby = "layout";
                  Console_Printf("[Tests] WARN %s not found - layout fallback %d,%d\n", actions[i].bmp, outx.value, outy.value);
                }
            }
          if(status == 0)
            {
              Screen_SetFocus(appname, windowtitle);
              Sleep(16);
              InpSim_Mouse_Click(outx.value, outy.value);
              Console_Printf("[Tests] Click %s at %d,%d (%s)\n", actions[i].bmp, outx.value, outy.value, foundby);
            }
           else
            {
              stepresult = "FAIL";
              Console_Printf("[Tests] FAIL find %s\n", actions[i].bmp);
              if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);
              if(listloaded) TraceTests_DeleteAll();
              if(evidenceok) EvidenceEnd();
              Console_Printf("[Tests] FAIL %s / %s (Screen_GetPosXY)\n", scriptname, session);
              return;
            }
        }
      else if(actions[i].type == "wait")
        {
          stepdesc = "wait " + actions[i].bmp;
          if(Screen_WaitBitmap(appname, windowtitle, actions[i].bmp, __qa_timeout_ms, actions[i].intervalms))
            {
              Console_Printf("[Tests] PASS wait %s\n", actions[i].bmp);
            }
           else
            {
              stepresult = "FAIL";
              Console_Printf("[Tests] FAIL wait %s (timeout)\n", actions[i].bmp);
              if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);
              if(listloaded) TraceTests_DeleteAll();
              if(evidenceok) EvidenceEnd();
              Console_Printf("[Tests] FAIL %s / %s (Screen_WaitBitmap)\n", scriptname, session);
              return;
            }
        }
      else if(actions[i].type == "text")
        {
          stepdesc = "text";
          InpSim_Key_ClickByText(actions[i].value, 30);
          Console_Printf("[Tests] Type text (%d chars)\n", actions[i].value.length);
        }
      else if(actions[i].type == "keydown")
        {
          stepdesc = "keydown " + actions[i].value;
          InpSim_Key_PressByLiteral(actions[i].value);
          var realms = Timer_GetMilliSeconds();
          Console_Printf("[Tests] KeyDown %s (want=%d real=%d diff=%d)\n", actions[i].value, targetms, realms, realms - targetms);
        }
      else if(actions[i].type == "keyup")
        {
          stepdesc = "keyup " + actions[i].value;
          InpSim_Key_UnPressByLiteral(actions[i].value);
          var realms = Timer_GetMilliSeconds();
          Console_Printf("[Tests] KeyUp %s (want=%d real=%d diff=%d)\n", actions[i].value, targetms, realms, realms - targetms);
        }
      else if(actions[i].type == "key")
        {
          stepdesc = "key " + actions[i].value;
          InpSim_Key_ClickByLiteral(actions[i].value, 30);
          Console_Printf("[Tests] Key %s\n", actions[i].value);
        }

      if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);
    }

  if(listloaded) TraceTests_DeleteAll();
  if(evidenceok) EvidenceEnd();
  Console_Printf("[Tests] End %s / %s\n", scriptname, session);
}

function Timed_002()
{
  var scriptname  = GetNameScript();
  var session     = "Timed_002";
  var appname     = "kingsquest.exe";
  var apppath     = "D:/KingsQuest/kingsquest.exe";
  var windowtitle     = "KingsQuest";
  var winx        = 100;
  var winy        = 69;
  var winw        = 640;
  var winh        = 400;
  var outx = { value: 0 };
  var outy = { value: 0 };
  var i = 0;
  var status = 1;
  var stepresult = "PASS";
  var stepdesc = "";
  var catalogpath = "";
  var listloaded = false;

  Console_Printf("[Tests] Start %s / %s\n", scriptname, session);

  var evidenceok = EvidenceStart(scriptname);
  if(!evidenceok)
    {
      Console_Printf("[Tests] WARN EvidenceStart/FileCSV _ continuing without CSV\n");
    }
   else
    {
      Console_Printf("[Tests] Evidence CSV %s\n", FileCSV_GetPath());
    }

  catalogpath = GetPathScript() + ListTestFileName(scriptname);
  if(IsItExists(catalogpath))
    {
      if(TraceTests_Load(catalogpath))
        {
          listloaded = true;
          if(evidenceok) EvidenceAdd("", "TraceTests_Load", "PASS");
          Console_Printf("[Tests] ListTest loaded %s\n", catalogpath);
        }
       else
        {
          if(evidenceok) EvidenceAdd("", "TraceTests_Load", "FAIL");
          Console_Printf("[Tests] FAIL TraceTests_Load %s\n", catalogpath);
        }
    }
   else
    {
      if(evidenceok) EvidenceAdd("", "TraceTests_Load", "SKIP");
      Console_Printf("[Tests] ListTest not found (optional) %s\n", catalogpath);
    }

  // Application is started/focused from main() via EnsureApplication_<app>() before this test.
  if(!ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh))
    {
      Console_Printf("[Tests] FAIL layout/focus before %s\n", session);
      if(listloaded) TraceTests_DeleteAll();
      if(evidenceok) EvidenceEnd();
      return;
    }
  // Tighter match reduces false positives on small placeholder / icon crops.
  Screen_SetBmpFindCFG(8, 25);

  var actions = [
    { type: "keydown", value: "LEFT ARROW", delayms: 3186 },
    { type: "keyup", value: "LEFT ARROW", delayms: 141 },
    { type: "keydown", value: "UP ARROW", delayms: 3472 },
    { type: "keyup", value: "UP ARROW", delayms: 171 },
    { type: "text", value: "o", delayms: 4199 },
    { type: "text", value: "p", delayms: 393 },
    { type: "text", value: "e", delayms: 374 },
    { type: "text", value: "n", delayms: 416 },
    { type: "keydown", value: "SPACEBAR", delayms: 1367 },
    { type: "keyup", value: "SPACEBAR", delayms: 110 },
    { type: "text", value: "d", delayms: 728 },
    { type: "text", value: "o", delayms: 327 },
    { type: "text", value: "o", delayms: 296 },
    { type: "text", value: "r", delayms: 360 },
    { type: "keydown", value: "ENTER", delayms: 1008 },
    { type: "keyup", value: "ENTER", delayms: 78 },
    { type: "keydown", value: "ENTER", delayms: 5800 },
    { type: "keyup", value: "ENTER", delayms: 109 }
  ];

  if(evidenceok) FileCSV_SetAutoFlush(false);
  Timer_Reset();
  var targetms = 0;

  for(i = 0; i < actions.length; i++)
    {
      var waitms = actions[i].delayms;
      if(waitms == null || waitms == undefined) waitms = 0;
      targetms += waitms;
      // Never collapse keyup onto keydown when the absolute schedule is late —
      // zero-length holds are invisible to GetAsyncKeyState (KQ title / walks).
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

      if(actions[i].type == "move")
        {
          stepdesc = "move";
          var layoutwinx = { value: 0 };
          var layoutwiny = { value: 0 };
          if(Screen_GetPosXY(appname, windowtitle, layoutwinx, layoutwiny, __qa_timeout_ms) == 0)
            {
              InpSim_Mouse_SetPos(layoutwinx.value + actions[i].x, layoutwiny.value + actions[i].y);
              Console_Printf("[Tests] Move to %d,%d\n", layoutwinx.value + actions[i].x, layoutwiny.value + actions[i].y);
            }
           else
            {
              stepresult = "FAIL";
              Console_Printf("[Tests] FAIL move (window pos)\n");
            }
        }
      else if(actions[i].type == "click")
        {
          var foundby = "bmp";
          outx = { value: 0 };
          outy = { value: 0 };
          stepdesc = "click " + actions[i].bmp;
          status = Screen_GetPosXY(appname, windowtitle, actions[i].bmp, outx, outy, __qa_timeout_ms);
          var layoutwinx = { value: 0 };
          var layoutwiny = { value: 0 };
          var havewin = (Screen_GetPosXY(appname, windowtitle, layoutwinx, layoutwiny, __qa_timeout_ms) == 0);
          // Reject false-positive bitmap hits far from the recorded layout anchor.
          if((status == 0) && havewin)
            {
              var expx = layoutwinx.value + actions[i].x;
              var expy = layoutwiny.value + actions[i].y;
              var dx = outx.value - expx;
              var dy = outy.value - expy;
              if(dx < 0) dx = -dx;
              if(dy < 0) dy = -dy;
              if((dx > 120) || (dy > 120))
                {
                  Console_Printf("[Tests] WARN %s bmp hit far from layout (dx=%d dy=%d at %d,%d) - using layout %d,%d\n",
                                actions[i].bmp, dx, dy, outx.value, outy.value, expx, expy);
                  outx.value = expx;
                  outy.value = expy;
                  foundby = "layout-sanity";
                }
            }
          if(status != 0)
            {
              if(havewin)
                {
                  outx.value = layoutwinx.value + actions[i].x;
                  outy.value = layoutwiny.value + actions[i].y;
                  status = 0;
                  foundby = "layout";
                  Console_Printf("[Tests] WARN %s not found - layout fallback %d,%d\n", actions[i].bmp, outx.value, outy.value);
                }
            }
          if(status == 0)
            {
              Screen_SetFocus(appname, windowtitle);
              Sleep(16);
              InpSim_Mouse_Click(outx.value, outy.value);
              Console_Printf("[Tests] Click %s at %d,%d (%s)\n", actions[i].bmp, outx.value, outy.value, foundby);
            }
           else
            {
              stepresult = "FAIL";
              Console_Printf("[Tests] FAIL find %s\n", actions[i].bmp);
              if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);
              if(listloaded) TraceTests_DeleteAll();
              if(evidenceok) EvidenceEnd();
              Console_Printf("[Tests] FAIL %s / %s (Screen_GetPosXY)\n", scriptname, session);
              return;
            }
        }
      else if(actions[i].type == "wait")
        {
          stepdesc = "wait " + actions[i].bmp;
          if(Screen_WaitBitmap(appname, windowtitle, actions[i].bmp, __qa_timeout_ms, actions[i].intervalms))
            {
              Console_Printf("[Tests] PASS wait %s\n", actions[i].bmp);
            }
           else
            {
              stepresult = "FAIL";
              Console_Printf("[Tests] FAIL wait %s (timeout)\n", actions[i].bmp);
              if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);
              if(listloaded) TraceTests_DeleteAll();
              if(evidenceok) EvidenceEnd();
              Console_Printf("[Tests] FAIL %s / %s (Screen_WaitBitmap)\n", scriptname, session);
              return;
            }
        }
      else if(actions[i].type == "text")
        {
          stepdesc = "text";
          InpSim_Key_ClickByText(actions[i].value, 30);
          Console_Printf("[Tests] Type text (%d chars)\n", actions[i].value.length);
        }
      else if(actions[i].type == "keydown")
        {
          stepdesc = "keydown " + actions[i].value;
          InpSim_Key_PressByLiteral(actions[i].value);
          var realms = Timer_GetMilliSeconds();
          Console_Printf("[Tests] KeyDown %s (want=%d real=%d diff=%d)\n", actions[i].value, targetms, realms, realms - targetms);
        }
      else if(actions[i].type == "keyup")
        {
          stepdesc = "keyup " + actions[i].value;
          InpSim_Key_UnPressByLiteral(actions[i].value);
          var realms = Timer_GetMilliSeconds();
          Console_Printf("[Tests] KeyUp %s (want=%d real=%d diff=%d)\n", actions[i].value, targetms, realms, realms - targetms);
        }
      else if(actions[i].type == "key")
        {
          stepdesc = "key " + actions[i].value;
          InpSim_Key_ClickByLiteral(actions[i].value, 30);
          Console_Printf("[Tests] Key %s\n", actions[i].value);
        }

      if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);
    }

  if(listloaded) TraceTests_DeleteAll();
  if(evidenceok) EvidenceEnd();
  Console_Printf("[Tests] End %s / %s\n", scriptname, session);
}

function Timed_003()
{
  var scriptname  = GetNameScript();
  var session     = "Timed_003";
  var appname     = "kingsquest.exe";
  var apppath     = "D:/KingsQuest/kingsquest.exe";
  var windowtitle     = "KingsQuest";
  var winx        = 100;
  var winy        = 69;
  var winw        = 640;
  var winh        = 400;
  var outx = { value: 0 };
  var outy = { value: 0 };
  var i = 0;
  var status = 1;
  var stepresult = "PASS";
  var stepdesc = "";
  var catalogpath = "";
  var listloaded = false;

  Console_Printf("[Tests] Start %s / %s\n", scriptname, session);

  var evidenceok = EvidenceStart(scriptname);
  if(!evidenceok)
    {
      Console_Printf("[Tests] WARN EvidenceStart/FileCSV _ continuing without CSV\n");
    }
   else
    {
      Console_Printf("[Tests] Evidence CSV %s\n", FileCSV_GetPath());
    }

  catalogpath = GetPathScript() + ListTestFileName(scriptname);
  if(IsItExists(catalogpath))
    {
      if(TraceTests_Load(catalogpath))
        {
          listloaded = true;
          if(evidenceok) EvidenceAdd("", "TraceTests_Load", "PASS");
          Console_Printf("[Tests] ListTest loaded %s\n", catalogpath);
        }
       else
        {
          if(evidenceok) EvidenceAdd("", "TraceTests_Load", "FAIL");
          Console_Printf("[Tests] FAIL TraceTests_Load %s\n", catalogpath);
        }
    }
   else
    {
      if(evidenceok) EvidenceAdd("", "TraceTests_Load", "SKIP");
      Console_Printf("[Tests] ListTest not found (optional) %s\n", catalogpath);
    }

  // Application is started/focused from main() via EnsureApplication_<app>() before this test.
  if(!ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh))
    {
      Console_Printf("[Tests] FAIL layout/focus before %s\n", session);
      if(listloaded) TraceTests_DeleteAll();
      if(evidenceok) EvidenceEnd();
      return;
    }
  // Tighter match reduces false positives on small placeholder / icon crops.
  Screen_SetBmpFindCFG(8, 25);

  var actions = [
  ];

  if(evidenceok) FileCSV_SetAutoFlush(false);
  Timer_Reset();
  var targetms = 0;

  for(i = 0; i < actions.length; i++)
    {
      var waitms = actions[i].delayms;
      if(waitms == null || waitms == undefined) waitms = 0;
      targetms += waitms;
      // Never collapse keyup onto keydown when the absolute schedule is late —
      // zero-length holds are invisible to GetAsyncKeyState (KQ title / walks).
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

      if(actions[i].type == "move")
        {
          stepdesc = "move";
          var layoutwinx = { value: 0 };
          var layoutwiny = { value: 0 };
          if(Screen_GetPosXY(appname, windowtitle, layoutwinx, layoutwiny, __qa_timeout_ms) == 0)
            {
              InpSim_Mouse_SetPos(layoutwinx.value + actions[i].x, layoutwiny.value + actions[i].y);
              Console_Printf("[Tests] Move to %d,%d\n", layoutwinx.value + actions[i].x, layoutwiny.value + actions[i].y);
            }
           else
            {
              stepresult = "FAIL";
              Console_Printf("[Tests] FAIL move (window pos)\n");
            }
        }
      else if(actions[i].type == "click")
        {
          var foundby = "bmp";
          outx = { value: 0 };
          outy = { value: 0 };
          stepdesc = "click " + actions[i].bmp;
          status = Screen_GetPosXY(appname, windowtitle, actions[i].bmp, outx, outy, __qa_timeout_ms);
          var layoutwinx = { value: 0 };
          var layoutwiny = { value: 0 };
          var havewin = (Screen_GetPosXY(appname, windowtitle, layoutwinx, layoutwiny, __qa_timeout_ms) == 0);
          // Reject false-positive bitmap hits far from the recorded layout anchor.
          if((status == 0) && havewin)
            {
              var expx = layoutwinx.value + actions[i].x;
              var expy = layoutwiny.value + actions[i].y;
              var dx = outx.value - expx;
              var dy = outy.value - expy;
              if(dx < 0) dx = -dx;
              if(dy < 0) dy = -dy;
              if((dx > 120) || (dy > 120))
                {
                  Console_Printf("[Tests] WARN %s bmp hit far from layout (dx=%d dy=%d at %d,%d) - using layout %d,%d\n",
                                actions[i].bmp, dx, dy, outx.value, outy.value, expx, expy);
                  outx.value = expx;
                  outy.value = expy;
                  foundby = "layout-sanity";
                }
            }
          if(status != 0)
            {
              if(havewin)
                {
                  outx.value = layoutwinx.value + actions[i].x;
                  outy.value = layoutwiny.value + actions[i].y;
                  status = 0;
                  foundby = "layout";
                  Console_Printf("[Tests] WARN %s not found - layout fallback %d,%d\n", actions[i].bmp, outx.value, outy.value);
                }
            }
          if(status == 0)
            {
              Screen_SetFocus(appname, windowtitle);
              Sleep(16);
              InpSim_Mouse_Click(outx.value, outy.value);
              Console_Printf("[Tests] Click %s at %d,%d (%s)\n", actions[i].bmp, outx.value, outy.value, foundby);
            }
           else
            {
              stepresult = "FAIL";
              Console_Printf("[Tests] FAIL find %s\n", actions[i].bmp);
              if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);
              if(listloaded) TraceTests_DeleteAll();
              if(evidenceok) EvidenceEnd();
              Console_Printf("[Tests] FAIL %s / %s (Screen_GetPosXY)\n", scriptname, session);
              return;
            }
        }
      else if(actions[i].type == "wait")
        {
          stepdesc = "wait " + actions[i].bmp;
          if(Screen_WaitBitmap(appname, windowtitle, actions[i].bmp, __qa_timeout_ms, actions[i].intervalms))
            {
              Console_Printf("[Tests] PASS wait %s\n", actions[i].bmp);
            }
           else
            {
              stepresult = "FAIL";
              Console_Printf("[Tests] FAIL wait %s (timeout)\n", actions[i].bmp);
              if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);
              if(listloaded) TraceTests_DeleteAll();
              if(evidenceok) EvidenceEnd();
              Console_Printf("[Tests] FAIL %s / %s (Screen_WaitBitmap)\n", scriptname, session);
              return;
            }
        }
      else if(actions[i].type == "text")
        {
          stepdesc = "text";
          InpSim_Key_ClickByText(actions[i].value, 30);
          Console_Printf("[Tests] Type text (%d chars)\n", actions[i].value.length);
        }
      else if(actions[i].type == "keydown")
        {
          stepdesc = "keydown " + actions[i].value;
          InpSim_Key_PressByLiteral(actions[i].value);
          var realms = Timer_GetMilliSeconds();
          Console_Printf("[Tests] KeyDown %s (want=%d real=%d diff=%d)\n", actions[i].value, targetms, realms, realms - targetms);
        }
      else if(actions[i].type == "keyup")
        {
          stepdesc = "keyup " + actions[i].value;
          InpSim_Key_UnPressByLiteral(actions[i].value);
          var realms = Timer_GetMilliSeconds();
          Console_Printf("[Tests] KeyUp %s (want=%d real=%d diff=%d)\n", actions[i].value, targetms, realms, realms - targetms);
        }
      else if(actions[i].type == "key")
        {
          stepdesc = "key " + actions[i].value;
          InpSim_Key_ClickByLiteral(actions[i].value, 30);
          Console_Printf("[Tests] Key %s\n", actions[i].value);
        }

      if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);
    }

  if(listloaded) TraceTests_DeleteAll();
  if(evidenceok) EvidenceEnd();
  Console_Printf("[Tests] End %s / %s\n", scriptname, session);
}

function main()
{
  if(!EnsureApplication_kingsquest_exe()) return;
  Timed_001();
  Timed_002();
  Timed_003();
}
