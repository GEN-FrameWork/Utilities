/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       ActionScriptQA.cpp
* 
* @class      ACTIONSCRIPTQA
* @brief      Locomotive Operations for Kinetic Inspections
* @ingroup    UTILITIES
* 
* @copyright  EndoraSoft. All rights reserved.
* 
* @cond
* Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
* documentation files(the "Software"), to deal in the Software without restriction, including without limitation
* the rights to use, copy, modify, merge, publish, distribute, sublicense, and/ or sell copies of the Software,
* and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
* 
* The above copyright notice and this permission notice shall be included in all copies or substantial portions of
* the Software.
* 
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
* THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
* SOFTWARE.
* @endcond
* 
* --------------------------------------------------------------------------------------------------------------------*/

/*---- PRECOMPILATION INCLUDES ----------------------------------------------------------------------------------------*/
#pragma region PRECOMPILATION_INCLUDES

#include "GEN_Defines.h"
#include "ActionScriptQA_TranslateID.h"

#pragma endregion


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/
#pragma region INCLUDES

#include "ActionScriptQA.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>

#include "VersionFrameWork.h"

#include "XPath.h"
#include "XDateTime.h"
#include "XTimer.h"
#include "XFactory.h"
#include "XRand.h"
#include "XDir.h"
#include "XString.h"
#include "XSystem.h"
#include "XLog.h"
#include "XConsole.h"
#include "XFileTXT.h"
#include "XFileCSV.h"
#include "XFileXML.h"
#include "XTranslation.h"
#include "XTranslation_GEN.h"
#include "XScheduler.h"
#include "XScheduler_XEvent.h"
#include "XThread.h"
#include "XTrace.h"
#include "XObserver.h"
#include "XProcessManager.h"

#ifdef WINDOWS
#include <windows.h>
#endif

#include "XSleep.h"

#include "HashMD5.h"

#include "DIOFactory.h"
#include "DIOStreamDeviceIP.h"
#include "DIOStreamIPLocalEnumDevices.h"
#include "DIOStreamTCPIPConfig.h"
#include "DIOStreamTCPIP.h"

#include "DIOWebClient_XEvent.h"
#include "DIOWebClient.h"

#include "DIOCheckTCPIPConnections.h"
#include "DIOCheckInternetConnection.h"

#include "DIOScraperWeb.h"
#include "DIOScraperWebPublicIP.h"
#include "DIOScraperWebGeolocationIP.h"
#include "DIOScraperWebUserAgentID.h"

#include "APPFlowBase.h"
#include "APPFlowExtended.h"
#include "APPFlowLog.h"



#include "Script_Language_G.h"
#include "Script_Language_Lua.h"
#include "Script_Language_Javascript.h"
#include "Script_Lib_Console.h"
#include "Script_Cache.h"

#include "GRPFactory.h"
#include "GRPScreen.h"
#include "GRPBitmap.h"
#include "GRPBitmapFile.h"
#include "GRPRect.h"

#include "XPathsManager.h"

#include "ActionScriptQA_CFG.h"

#include "INPManager.h"
#include "INPFactory.h"
#include "INPDevice.h"
#include "INPButton.h"
#include "INPSimulate.h"

#include "XMemory_Control.h"


#pragma endregion


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/
#pragma region GENERAL_VARIABLE

APPLICATIONCREATEINSTANCE(ACTIONSCRIPTQA, actionscriptqa)

#pragma endregion


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/
#pragma region CLASS_MEMBERS


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static void ActionScriptQA_FreeRunningList(XVECTOR<XPROCESS*>& applist)
* @brief      Release process entries returned by Application_GetRunningList.
*
*---------------------------------------------------------------------------------------------------------------------*/
static void ActionScriptQA_FreeRunningList(XVECTOR<XPROCESS*>& applist)
{
  applist.DeleteContents();
  applist.DeleteAll();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static XPROCESS* ActionScriptQA_FindRunningByHandle(XVECTOR<XPROCESS*>& applist, void* hwnd)
* @brief      Locate a running process entry by native window handle.
*
*---------------------------------------------------------------------------------------------------------------------*/
static XPROCESS* ActionScriptQA_FindRunningByHandle(XVECTOR<XPROCESS*>& applist, void* hwnd)
{
  if(!hwnd) return NULL;

  for(XDWORD c=0; c<applist.GetSize(); c++)
    {
      XPROCESS* process = applist.Get(c);
      if(process && (process->GetWindowHandle() == hwnd)) return process;
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static XPROCESS* ActionScriptQA_FindRunningByNameTitle(XVECTOR<XPROCESS*>& applist, XSTRING& appname, XSTRING& windowtitle)
* @brief      Locate a running process by executable name and optional window title.
*
*---------------------------------------------------------------------------------------------------------------------*/
static XPROCESS* ActionScriptQA_FindRunningByNameTitle(XVECTOR<XPROCESS*>& applist, XSTRING& appname, XSTRING& windowtitle)
{
  if(appname.IsEmpty()) return NULL;

  for(XDWORD c=0; c<applist.GetSize(); c++)
    {
      XPROCESS* process = applist.Get(c);
      if(!process || !process->GetWindowHandle()) continue;
      if(!process->GetName() || process->GetName()->Compare(appname, true) != 0) continue;

      if(windowtitle.IsEmpty()) return process;
      if(process->GetWindowTitle() && (process->GetWindowTitle()->Compare(windowtitle, true) == 0)) return process;
      if(process->GetWindowTitle() && (process->GetWindowTitle()->Find(windowtitle.Get(), true) != XSTRING_NOTFOUND)) return process;
    }

  return NULL;
}

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         ACTIONSCRIPTQA::ACTIONSCRIPTQA()
* @brief      Constructor
* @ingroup    
* 
* @return     Does not return anything. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
ACTIONSCRIPTQA::ACTIONSCRIPTQA() : XFSMACHINE(0)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         ACTIONSCRIPTQA::~ACTIONSCRIPTQA()
* @brief      Destructor
* @note       VIRTUAL
* @ingroup    
* 
* @return     Does not return anything. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
ACTIONSCRIPTQA::~ACTIONSCRIPTQA()
{
  ScriptRecord_Reset();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         ACTIONSCRIPTQA_SCRIPTRECORD_STEP::ACTIONSCRIPTQA_SCRIPTRECORD_STEP()
* @brief      Constructor
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
ACTIONSCRIPTQA_SCRIPTRECORD_STEP::ACTIONSCRIPTQA_SCRIPTRECORD_STEP()
{
  type     = ACTIONSCRIPTQA_SCRIPTRECORD_STEP_CLICK;
  layoutx  = 0;
  layouty  = 0;
  delayms  = 0;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         ACTIONSCRIPTQA_SCRIPTRECORD_STEP::~ACTIONSCRIPTQA_SCRIPTRECORD_STEP()
* @brief      Destructor
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
ACTIONSCRIPTQA_SCRIPTRECORD_STEP::~ACTIONSCRIPTQA_SCRIPTRECORD_STEP()
{
  bitmapname.Empty();
  text.Empty();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         ACTIONSCRIPTQA_SCRIPTRECORD_SESSION::ACTIONSCRIPTQA_SCRIPTRECORD_SESSION()
* @brief      Constructor
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
ACTIONSCRIPTQA_SCRIPTRECORD_SESSION::ACTIONSCRIPTQA_SCRIPTRECORD_SESSION()
{
  id    = 0;
  timed = false;
  winx  = 0;
  winy  = 0;
  winw  = 0;
  winh  = 0;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         ACTIONSCRIPTQA_SCRIPTRECORD_SESSION::~ACTIONSCRIPTQA_SCRIPTRECORD_SESSION()
* @brief      Destructor
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
ACTIONSCRIPTQA_SCRIPTRECORD_SESSION::~ACTIONSCRIPTQA_SCRIPTRECORD_SESSION()
{
  appname.Empty();
  apppath.Empty();
  windowtitle.Empty();
  appkey.Empty();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ACTIONSCRIPTQA::InitFSMachine()
* @brief      InitFSMachine
* @ingroup    
* 
* @return     bool : true if is succesful. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::InitFSMachine()
{
  if(!AddState( ACTIONSCRIPTQA_XFSMSTATE_NONE            ,
                ACTIONSCRIPTQA_XFSMEVENT_INI             , ACTIONSCRIPTQA_XFSMSTATE_INI           ,
                ACTIONSCRIPTQA_XFSMEVENT_END             , ACTIONSCRIPTQA_XFSMSTATE_END           ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( ACTIONSCRIPTQA_XFSMSTATE_INI             ,
                ACTIONSCRIPTQA_XFSMEVENT_UPDATE          , ACTIONSCRIPTQA_XFSMSTATE_UPDATE        ,
                ACTIONSCRIPTQA_XFSMEVENT_END             , ACTIONSCRIPTQA_XFSMSTATE_END           ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  if (!AddState(ACTIONSCRIPTQA_XFSMSTATE_UPDATE,
                ACTIONSCRIPTQA_XFSMEVENT_END             , ACTIONSCRIPTQA_XFSMSTATE_END           ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  if(!AddState( ACTIONSCRIPTQA_XFSMSTATE_END             ,
                ACTIONSCRIPTQA_XFSMEVENT_NONE            , ACTIONSCRIPTQA_XFSMSTATE_NONE          ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ACTIONSCRIPTQA::AppProc_Ini()
* @brief      AppProc_Ini
* @ingroup    
* 
* @return     bool : true if is succesful. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::AppProc_Ini()
{
  XSTRING string;
  XSTRING stringresult;
  XPATH   xpathsection;
  XPATH   xpath;
  bool    status;

  //-------------------------------------------------------------------------------------------------

  GEN_SET_VERSION(APPLICATION_NAMEAPP, APPLICATION_NAMEFILE, APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR, APPLICATION_OWNER, APPLICATION_YEAROFCREATION)

  Application_GetName()->Set(APPLICATION_NAMEAPP);

  //--------------------------------------------------------------------------------------------------

  // ACTIVATEXTHREADGROUP(XTHREADGROUPID_SCHEDULER);
  // ACTIVATEXTHREADGROUP(XTHREADGROUPID_DIOSTREAM);

  //--------------------------------------------------------------------------------------------------

  XTRACE_SETAPPLICATIONNAME((*Application_GetName()));
  XTRACE_SETAPPLICATIONVERSION(APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR);
  XTRACE_SETAPPLICATIONID(string);

  //--------------------------------------------------------------------------------------------------

  GEN_XPATHSMANAGER.AdjustRootPathDefault(APPFLOW_DEFAULT_DIRECTORY_ROOT);

  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS ,  APPFLOW_DEFAULT_DIRECTORY_GRAPHICS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_SCRIPTS  ,  APPFLOW_DEFAULT_DIRECTORY_SCRIPTS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_TESTS    ,  APPFLOW_DEFAULT_DIRECTORY_TESTS);

  GEN_XPATHSMANAGER.CreateAllPathSectionOnDisk();

  //--------------------------------------------------------------------------------------------------

  InitFSMachine();

  //--------------------------------------------------------------------------------------

  xmutexshowallstatus = GEN_XFACTORY.Create_Mutex();
  if(!xmutexshowallstatus) return false;

  //--------------------------------------------------------------------------------------------------
  // Load .lng before first APPFLOW_CFG access (constructor Ini/DoVariableMapping may use TL).

  { XPATH xpathsection;
    GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_ROOT, xpathsection);
    xpath.Create(3 , xpathsection.Get(), APPLICATION_NAMEFILE, XTRANSLATION_NAMEFILEEXT);
    if(!GEN_XTRANSLATION.Ini(xpath))
      {
        //return false;
      }
  }

  //--------------------------------------------------------------------------------------

  APPFLOW_CFG_SETAUTOMATICTRACETARGETS

  //--------------------------------------------------------------------------------------------------

  APPFLOW_EXTENDED.APPStart(&APPFLOW_CFG, this);

  // Mouse/keyboard for ScriptRecord (console app has no APPFlowGraphics screen owner).
  ScriptRecord_EnsureInputDevices();

  //--------------------------------------------------------------------------------------------------

  SetEvent(ACTIONSCRIPTQA_XFSMEVENT_INI);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ACTIONSCRIPTQA::AppProc_FirstUpdate()
* @brief      AppProc_FirstUpdate
* @ingroup    
* 
* @return     bool : true if is succesful. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::AppProc_FirstUpdate()
{
  //--------------------------------------------------------------------------------------

  xtimerupdateconsole = GEN_XFACTORY.CreateTimer();
  if(!xtimerupdateconsole) return false;

  xtimerscriptrun = GEN_XFACTORY.CreateTimer();
  if(!xtimerscriptrun) return false;

  if(!scriptsautorundone)
    {
      char* envautorun = getenv("ACTIONSCRIPTQA_AUTORUN");
      if(envautorun)
        {
          XSTRING autorun;

          autorun.Set(envautorun);
          bool runini = ((!autorun.Compare(NL("1"), true)) ||
                         (!autorun.Compare(NL("si"), true)) ||
                         (!autorun.Compare(NL("yes"), true)) ||
                         (!autorun.Compare(NL("true"), true)));
          // f8 / capture: same as pressing F8 (Tests_<prefix>001.js .. NNN.js).
          bool runcapture = ((!autorun.Compare(NL("f8"), true)) ||
                             (!autorun.Compare(NL("capture"), true)) ||
                             (!autorun.Compare(NL("sequence"), true)));
          if(runini || runcapture)
            {
              scriptsautorundone = true;

              // Ini-list (Space) often uses mouse clicks — park console. F8/capture uses
              // keyboard SendInput + SetFocus; Minimize steals FG and breaks layout.
              if(runini && GetConsole())
                {
                  GetConsole()->Minimize();
                }

              GEN_XSLEEP.MilliSeconds(400);
              if(runcapture) ScriptRecord_ExecCaptureSequence();
                        else ExecScripts();
            }
        }
    }

  //--------------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ACTIONSCRIPTQA::AppProc_Update()
* @brief      AppProc_Update
* @ingroup    
* 
* @return     bool : true if is succesful. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::AppProc_Update()
{
  if(GetEvent()==ACTIONSCRIPTQA_XFSMEVENT_NONE) // Not new event
    {
      switch(GetCurrentState())
        {
          case ACTIONSCRIPTQA_XFSMSTATE_NONE        : break;

          case ACTIONSCRIPTQA_XFSMSTATE_INI         : break;

          case ACTIONSCRIPTQA_XFSMSTATE_UPDATE      : if(GetExitType() == APPFLOWBASE_EXITTYPE_UNKNOWN)
                                                        {
                                                          if(ScriptRecord_IsActive())
                                                            {
                                                              ScriptRecord_Update();
                                                            }

                                                          if(xtimerupdateconsole)
                                                            {
                                                              if(!ScriptRecord_IsActive())
                                                                {
                                                                  if(xtimerupdateconsole->GetMeasureSeconds() >= 1)
                                                                    {
                                                                      Show_AllStatus();
                                                                      xtimerupdateconsole->Reset();
                                                                    }
                                                                }

                                                              if(console->KBHit())
                                                                {
                                                                  int key = console->GetChar();
                                                                  KeyValidSecuences(key);
                                                                }
                                                            }
                                                         }                            
                                                      break;

          case ACTIONSCRIPTQA_XFSMSTATE_END         : SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                                                      break;

        }
    }
   else //  New event
    {
      if(GetEvent()<ACTIONSCRIPTQA_LASTEVENT)
        {
          CheckTransition();

          switch(GetCurrentState())
            {
              case ACTIONSCRIPTQA_XFSMSTATE_NONE    : break;

              case ACTIONSCRIPTQA_XFSMSTATE_INI     : SetEvent(ACTIONSCRIPTQA_XFSMEVENT_UPDATE);
                                                      break;

              case ACTIONSCRIPTQA_XFSMSTATE_UPDATE  : break;

              case ACTIONSCRIPTQA_XFSMSTATE_END     : break;
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ACTIONSCRIPTQA::AppProc_End()
* @brief      AppProc_End
* @ingroup    
* 
* @return     bool : true if is succesful. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::AppProc_End()
{
  XSTRING string;
  XSTRING stringresult;

  //--------------------------------------------------------------------------------------

  SetEvent(ACTIONSCRIPTQA_XFSMEVENT_END);

  //--------------------------------------------------------------------------------------

  if(xmutexshowallstatus)
    {
      GEN_XFACTORY.Delete_Mutex(xmutexshowallstatus);
      xmutexshowallstatus = NULL;
    }

  //--------------------------------------------------------------------------------------

  if(xtimerscriptrun)
    {
      GEN_XFACTORY.DeleteTimer(xtimerscriptrun);
      xtimerscriptrun = NULL;
    }

  if(scriptrecord_steptimer)
    {
      GEN_XFACTORY.DeleteTimer(scriptrecord_steptimer);
      scriptrecord_steptimer = NULL;
    }

  if(xtimerupdateconsole)
    {
      GEN_XFACTORY.DeleteTimer(xtimerupdateconsole);
      xtimerupdateconsole = NULL;
    }

  {
    INPDEVICE* mouse = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_MOUSE);
    if(mouse) GEN_INPMANAGER.DelDevice(mouse);

    INPDEVICE* keyboard = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_KEYBOARD);
    if(keyboard) GEN_INPMANAGER.DelDevice(keyboard);
  }

  //--------------------------------------------------------------------------------------

  APPFLOW_EXTENDED.APPEnd();
  APPFLOW_EXTENDED.DelInstance();  
  APPFLOW_CFG.DelInstance();

  //--------------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::KeyValidSecuences(int key)
* @brief      Processes valid key sequences.
* @ingroup    EXAMPLES
*
* @param[in]  key : Key code to process.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::KeyValidSecuences(int key)
{
  XCHAR character = (XCHAR)key;

  // Console extended keys (F1..): first byte 0x00 / 0xE0, second = scan code.
  if((key == 0x00) || (key == 0xE0))
    {
      if(console && console->KBHit())
        {
          int scancode = console->GetChar();
          if(scancode == 0x3B) // F1 — capture without inter-input delays
            {
              ScriptRecord_StartOrNewSession(false);
              return true;
            }
          if(scancode == 0x3C) // F2 — capture with wall-clock delays
            {
              ScriptRecord_StartOrNewSession(true);
              return true;
            }
          if(scancode == 0x3D) // F3 — finish capture and write script
            {
              if(ScriptRecord_IsActive()) ScriptRecord_FinishSave();
              return true;
            }
          if(scancode == 0x3E) // F4 — discard current capture script
            {
              if(ScriptRecord_IsActive()) ScriptRecord_FinishDiscard();
              return true;
            }
          if((scancode == 0x3F) || (scancode == 0x40)) // F5 / F6 — INPDEVICE while capturing
            {
              return true;
            }
          if(scancode == 0x42) // F8 — run capture sequence Name001..NameNNN
            {
              if(ScriptRecord_IsActive())
                {
                  ScriptRecord_Print(NL("[Tests Exec] Capture is ON — press F3 (save) or F4 (discard) first."));
                }
               else
                {
                  ScriptRecord_ExecCaptureSequence();
                }
              return true;
            }
        }
    }

  if((character<32) || (character>127)) character = _C('?');
  APPFLOW_LOG_ENTRY(XLOGLEVEL_WARNING, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_KEY_PRESSED_0X), key, character);

  if(console) console->Printf(NL("\r    \r"));

  switch(key)
    {
      case 0x20 : if(ScriptRecord_IsActive())
                    {
                      ScriptRecord_Print(NL("[Tests Exec] Capture is ON — F3 save / F4 discard before Space (ini list) or F8 (capture sequence)."));
                    }
                   else
                    {
                      ExecScripts();
                    }
                  break;

      case 0x1B : // ESC: save+leave capture first, then exit app
                  if(ScriptRecord_IsActive())
                    {
                      ScriptRecord_FinishSave();
                    }
                   else
                    {
                      SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                    }
                  break;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ACTIONSCRIPTQA::ExecScripts()
* @brief      ExecScripts
* @ingroup    
* 
* @return     bool : true if is succesful. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ExecScripts()
{
  // Screen_SetFocus / UI automation steals WM focus from the host terminal. On Linux that
  // leaves stdin (ESC/Space) dead until the terminal is focused again _ capture and restore.
  void* inputfocus = NULL;
  if(console) console->Get_InputFocus(inputfocus);

  // Do not Minimize: that steals foreground rights and breaks SetForegroundWindow on the
  // target. Push the console behind without changing activation instead.
  #ifdef WINDOWS
  {
    HWND hconsole = GetConsoleWindow();
    if(hconsole)
      {
        SetWindowPos(hconsole, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
      }
  }
  #endif
  GEN_XSLEEP.MilliSeconds(150);

  if(xtimerglobal)  
    {
      xtimerglobal->Reset();
    }

  // F1/F4 rewrite Tests_Recorded.js in-process. SCRIPT_CACHE can still hold a prior Load
  // (including a truncated mid-record write). Flush all before running so Space after
  // finish never needs an ASQ restart.
  #ifdef SCRIPT_CACHE_ACTIVE
  GEN_SCRIPT_CACHE.Cache_DelAll();
  #endif

  XVECTOR<XSTRING*>* listscripts = APPFLOW_CFG.Scripts_GetAll();
  if(listscripts)
    {
      for(XDWORD c=0; c<listscripts->GetSize(); c++)
        {
          XSTRING* entry = listscripts->Get(c);
          if(!entry || entry->IsEmpty()) continue;
          Test_LoadAndRun(*entry);
        }
    }

  Test_RestoreDefaultGraphics();

  if(console)
    {
      // Set_Focus restores from minimized (SW_RESTORE) then takes foreground.
      if(inputfocus) console->Set_InputFocus(inputfocus);
                else console->Set_Focus();
    }
                                                 
  Show_BlankLine();
                                                  
  if(xtimerglobal)
    { 
      XSTRING string;
                                                      
      xtimerglobal->GetMeasureString(string, true);
      console->Printf(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_TOTAL_WORKING_TIME), string.Get());                                                      
    }

  Show_BlankLine();
  Show_BlankLine();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::Test_GetBaseName(XSTRING& scriptentry, XSTRING& basename)
* @brief      Basename of a CFG script entry (strip path and extension)
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::Test_GetBaseName(XSTRING& scriptentry, XSTRING& basename)
{
  basename.Empty();
  if(scriptentry.IsEmpty()) return false;

  XPATH entry(scriptentry);
  entry.GetNamefile(basename);
  if(basename.IsEmpty())
    {
      basename = scriptentry.Get();
    }

  return !basename.IsEmpty();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::Test_GetRootPath(XSTRING& basename, XPATH& testroot)
* @brief      Absolute path assets/Tests/<basename>
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::Test_GetRootPath(XSTRING& basename, XPATH& testroot)
{
  testroot.Empty();
  if(basename.IsEmpty()) return false;

  if(!GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_TESTS, testroot)) return false;
  testroot.Slash_Add();
  testroot += basename.Get();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::Test_EnsureLayout(XSTRING& basename)
* @brief      Create Tests/<basename>/{graphics,evidences}
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::Test_EnsureLayout(XSTRING& basename)
{
  XPATH testroot;
  if(!Test_GetRootPath(basename, testroot)) return false;

  XDIR* xdir = GEN_XFACTORY.Create_Dir();
  if(!xdir) return false;

  if(!xdir->Exist(testroot)) xdir->Make(testroot, true);

  XPATH graphics = testroot;
  graphics.Slash_Add();
  graphics += NL("graphics");
  if(!xdir->Exist(graphics)) xdir->Make(graphics, true);

  XPATH evidences = testroot;
  evidences.Slash_Add();
  evidences += NL("evidences");
  if(!xdir->Exist(evidences)) xdir->Make(evidences, true);

  GEN_XFACTORY.Delete_Dir(xdir);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::Test_BindGraphics(XSTRING& basename)
* @brief      Point GRAPHICS section at Tests/<basename>/graphics
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::Test_BindGraphics(XSTRING& basename)
{
  if(basename.IsEmpty()) return false;

  XSTRING section;
  section.Format(NL("%s/%s/graphics"), APPFLOW_DEFAULT_DIRECTORY_TESTS, basename.Get());
  return GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, section.Get());
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::Test_RestoreDefaultGraphics()
* @brief      Restore GRAPHICS section to assets/graphics
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::Test_RestoreDefaultGraphics()
{
  return GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, APPFLOW_DEFAULT_DIRECTORY_GRAPHICS);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::Test_LoadAndRun(XSTRING& scriptentry)
* @brief      Load and run one test from assets/Tests/<base>/<base>.js
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::Test_LoadAndRun(XSTRING& scriptentry)
{
  XSTRING entry = scriptentry.Get();
  SCRIPT::EliminateExtraChars(&entry);
  if(entry.IsEmpty()) return false;

  // File stem may be sequenced (Tests_Recorded001 / Tests_KQ158001); folder is the
  // prefix with exactly three trailing sequence digits removed — not all digits
  // (otherwise Tests_KQ158001 would wrongly become Tests_KQ).
  XPATH   entrypath(entry);
  XSTRING filestem;
  XSTRING nameext;
  entrypath.GetNamefile(filestem);
  entrypath.GetNamefileExt(nameext);
  if(filestem.IsEmpty()) filestem = entry.Get();
  if(nameext.IsEmpty())
    {
      nameext = filestem.Get();
      nameext += NL(".js");
    }

  XSTRING basename = filestem.Get();
  {
    int len = (int)basename.GetSize();
    if(len > 3)
      {
        bool threedigits = true;
        for(int c = len - 3; c < len; c++)
          {
            XCHAR ch = basename.Get()[c];
            if((ch < _C('0')) || (ch > _C('9'))) { threedigits = false; break; }
          }
        if(threedigits)
          {
            XSTRING folder;
            for(int c = 0; c < len - 3; c++) folder.Add(basename.Get()[c]);
            if(!folder.IsEmpty()) basename = folder.Get();
          }
      }
  }

  // Prefer assets/Tests/<folder>/<file> (recorder layout). Fall back to assets/scripts/<file>.
  XPATH xpath;
  XPATH xpathscripts;
  bool  found = false;

  XDIR* xdir = GEN_XFACTORY.Create_Dir();
  if(!xdir) return false;

  if(Test_GetRootPath(basename, xpath))
    {
      xpath.Slash_Add();
      xpath += nameext.Get();
      found = xdir->Exist(xpath);
    }

  if(!found)
    {
      if(GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_SCRIPTS, xpathscripts))
        {
          xpathscripts.Slash_Add();
          xpathscripts += nameext.Get();
          if(xdir->Exist(xpathscripts))
            {
              xpath = xpathscripts;
              found = true;
              ScriptRecord_Print(NL("[Tests Exec] Using legacy scripts path: %s"), xpath.Get());
            }
        }
    }

  GEN_XFACTORY.Delete_Dir(xdir);

  if(!found)
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_TESTS_CANNOT_LOAD), nameext.Get());
      ScriptRecord_Print(NL("[Tests Exec] Expected: assets/Tests/%s/%s (or assets/scripts/%s)"), basename.Get(), nameext.Get(), nameext.Get());
      return false;
    }

  if(!Test_EnsureLayout(basename)) return false;
  if(!Test_BindGraphics(basename)) return false;

  SCRIPT* script = SCRIPT::Create(nameext.Get());
  if(!script)
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_TESTS_CANNOT_CREATE_SCRIPT_ENGINE_FOR), nameext.Get());
      Test_RestoreDefaultGraphics();
      return false;
    }

  // Surface SyntaxError / runtime errors on the ASQ console.
  SubscribeEvent(SCRIPT_XEVENT_TYPE_ERROR, script);
  SubscribeEvent(SCRIPT_XEVENT_TYPE_BREAK, script);

  AdjustLibraries(script);

  // Recorder rewrites Tests_Recorded.js in-process. SCRIPT_CACHE keeps the first Load
  // forever unless cleared — Space after F1/F4 would re-run a stale/truncated blob until
  // ASQ restart. Always load the file currently on disk.
  #ifdef SCRIPT_CACHE_ACTIVE
  {
    GEN_SCRIPT_CACHE.Cache_DelAll();
    XPATH cachepath = xpath;
    cachepath.Slash_Normalize(false);
    GEN_SCRIPT_CACHE.Cache_Del(GEN_SCRIPT_CACHE.GenerateID(cachepath));
    cachepath = xpath;
    cachepath.Slash_Normalize(true);
    GEN_SCRIPT_CACHE.Cache_Del(GEN_SCRIPT_CACHE.GenerateID(cachepath));
  }
  #endif

  // Prefer native separators for CreateFile after in-process rewrite/rename.
  xpath.Slash_Normalize(true);

  bool loadedok = script->Load(xpath);
  if(!loadedok)
    {
      // SCRIPT::Load can fail after F1/F4 (5MB read alloc, share lock, IsBinary size0).
      // Bypass with a fresh XFILETXT and inject into the engine — file on disk is source of truth.
      ScriptRecord_Print(NL("[Tests Exec] SCRIPT::Load failed — retrying direct disk read: %s"), xpath.Get());

      XFILETXT direct;
      if(direct.Open(xpath, true) && direct.ReadAllFile())
        {
          XSTRING* body = script->GetScript();
          if(body)
            {
              body->Empty();
              for(int c=0; c<direct.GetNLines(); c++)
                {
                  XSTRING* line = direct.GetLine(c);
                  if(line) (*body) += line->Get();
                  script->AddReturnByType();
                }
              loadedok = !body->IsEmpty();
              if(loadedok)
                {
                  XPATH* spath = script->GetPath();
                  if(spath) (*spath) = xpath.Get();
                  xpath.GetNamefileExt(*script->GetNameScript());
                  ScriptRecord_Print(NL("[Tests Exec] Direct disk read OK (%d lines, %d chars)."),
                                     direct.GetNLines(), (int)body->GetSize());
                }
            }
          direct.Close();
        }
       else
        {
          if(direct.IsOpen()) direct.Close();

          XFILE* probe = GEN_XFACTORY.Create_File();
          if(probe)
            {
              bool   exists = probe->Exist(xpath);
              XQWORD size   = 0;
              bool   opened = false;
              #ifdef WINDOWS
              DWORD  werr   = 0;
              #endif
              if(exists)
                {
                  opened = probe->Open(xpath, true);
                  #ifdef WINDOWS
                  if(!opened) werr = GetLastError();
                  #endif
                  if(opened)
                    {
                      size = probe->GetSize();
                      probe->Close();
                    }
                }
              #ifdef WINDOWS
              ScriptRecord_Print(NL("[Tests Exec] Disk probe: exists=%d open=%d size=%llu GetLastError=%u"),
                                 exists ? 1 : 0, opened ? 1 : 0, (unsigned long long)size, (unsigned)werr);
              #else
              ScriptRecord_Print(NL("[Tests Exec] Disk probe: exists=%d open=%d size=%llu"),
                                 exists ? 1 : 0, opened ? 1 : 0, (unsigned long long)size);
              #endif
              GEN_XFACTORY.Delete_File(probe);
            }
        }
    }

  if(!loadedok)
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_TESTS_CANNOT_LOAD), xpath.Get());
      UnSubscribeEvent(SCRIPT_XEVENT_TYPE_ERROR, script);
      UnSubscribeEvent(SCRIPT_XEVENT_TYPE_BREAK, script);
      GEN_DELETE script;
      Test_RestoreDefaultGraphics();
      return false;
    }

  XSTRING* loaded = script->GetScript();
  if(!loaded || loaded->IsEmpty())
    {
      ScriptRecord_Print(NL("[Tests Exec] ERROR: loaded script is empty: %s"), xpath.Get());
      UnSubscribeEvent(SCRIPT_XEVENT_TYPE_ERROR, script);
      UnSubscribeEvent(SCRIPT_XEVENT_TYPE_BREAK, script);
      GEN_DELETE script;
      Test_RestoreDefaultGraphics();
      return false;
    }

  if(loaded->Find(NL("function main"), false) == XSTRING_NOTFOUND)
    {
      ScriptRecord_Print(NL("[Tests Exec] ERROR: script has no function main() (truncated/incomplete write?): %s (%d chars)"),
                         xpath.Get(), (int)loaded->GetSize());
      UnSubscribeEvent(SCRIPT_XEVENT_TYPE_ERROR, script);
      UnSubscribeEvent(SCRIPT_XEVENT_TYPE_BREAK, script);
      GEN_DELETE script;
      Test_RestoreDefaultGraphics();
      return false;
    }

  {
    int balance = 0;
    XCHAR* p = loaded->Get();
    for(XDWORD i=0; p && i<loaded->GetSize(); i++)
      {
        if(p[i] == _C('{')) balance++;
        else if(p[i] == _C('}')) balance--;
      }
    if(balance != 0)
      {
        ScriptRecord_Print(NL("[Tests Exec] ERROR: unbalanced braces (%d) — refusing to run (likely truncated): %s"),
                           balance, xpath.Get());
        UnSubscribeEvent(SCRIPT_XEVENT_TYPE_ERROR, script);
        UnSubscribeEvent(SCRIPT_XEVENT_TYPE_BREAK, script);
        GEN_DELETE script;
        Test_RestoreDefaultGraphics();
        return false;
      }
  }

  ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_TESTS_RUNNING), xpath.Get());
  script->Run();
  UnSubscribeEvent(SCRIPT_XEVENT_TYPE_ERROR, script);
  UnSubscribeEvent(SCRIPT_XEVENT_TYPE_BREAK, script);
  GEN_DELETE script;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ACTIONSCRIPTQA::Show_ActionScriptQAStatus()
* @brief      Show_ActionScriptQAStatus
* @ingroup    
* 
* @return     bool : true if is succesful. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::Show_ActionScriptQAStatus()
{
  XSTRING string;
  XSTRING string2;

  string  = TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPT_STATUS);
  string2.Format(NL("%s"), script->GetNameScript()->Get());

  Show_Line(string, string2);


  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ACTIONSCRIPTQA::Show_AllStatus()
* @brief      Show_AllStatus
* @ingroup    
* 
* @return     bool : true if is succesful. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::Show_AllStatus()
{
  console->Clear();

  if(xmutexshowallstatus) xmutexshowallstatus->Lock();

  APPFLOW_EXTENDED.ShowAll();

  if(xmutexshowallstatus) xmutexshowallstatus->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void ACTIONSCRIPTQA::AdjustLibraries(SCRIPT* script)
* @brief      AdjustLibraries
* @ingroup    
* 
* @param[in]  script : 
* 
* @return     void : does not return anything. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
void ACTIONSCRIPTQA::AdjustLibraries(SCRIPT* script)
{
  if(!script)
    {
      return;
    }

  #ifdef SCRIPT_LIB_CFG_ACTIVE
  
  SCRIPT_SET_LIB_CFG(script, APP_CFG);

  #endif

  #ifdef SCRIPT_LIB_CONSOLE_ACTIVE

  if(actionscriptqa && actionscriptqa->GetConsole())
    {
      SCRIPT_SET_LIB_CONSOLE(script, actionscriptqa->GetConsole());
    }

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void ACTIONSCRIPTQA::HandleEvent_Script(SCRIPT_XEVENT* event)
* @brief      Handle Event for the observer manager of this class
* @note       INTERNAL
* @ingroup    
* 
* @param[in]  event : 
* 
* @return     void : does not return anything. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
void ACTIONSCRIPTQA::HandleEvent_Script(SCRIPT_XEVENT* event)
{
  if(!event) return;

  switch(event->GetEventType())
    {
      case SCRIPT_XEVENT_TYPE_ERROR :
        // Console (not XTRACE): ASQ user-facing output goes through the console.
        ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPT_ERROR_LINE),
                           event->GetError(),
                           event->GetErrorText() ? event->GetErrorText()->Get() : NL(""),
                           event->GetNLine(),
                           event->GetCurrentToken() ? event->GetCurrentToken()->Get() : NL(""));
        break;

      case SCRIPT_XEVENT_TYPE_BREAK :
        ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPT_BREAK_LINE),
                           event->GetNLine(),
                           event->GetCurrentToken() ? event->GetCurrentToken()->Get() : NL(""));
        break;

      default :
        break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void ACTIONSCRIPTQA::HandleEvent(XEVENT* xevent)
* @brief      Handle Event for the observer manager of this class
* @note       INTERNAL
* @ingroup    
* 
* @param[in]  xevent : 
* 
* @return     void : does not return anything. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
void ACTIONSCRIPTQA::HandleEvent(XEVENT* xevent)
{
  if(!xevent) return;

  switch(xevent->GetEventFamily())
    {
       case XEVENT_TYPE_SCRIPT     : { SCRIPT_XEVENT* event = (SCRIPT_XEVENT*)xevent;
                                       if(!event) return;

                                       HandleEvent_Script(event);
                                     }
                                     break; 
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void ACTIONSCRIPTQA::Clean()
* @brief      Clean the attributes of the class: Default initialice
* @note       INTERNAL
* @ingroup    
* 
* @return     void : does not return anything. 
* 
* --------------------------------------------------------------------------------------------------------------------*/
void ACTIONSCRIPTQA::Clean()
{
  xtimerupdateconsole         = NULL;
  xtimerscriptrun             = NULL;

  xmutexshowallstatus         = NULL;

  script                      = NULL;
  scriptsautorundone          = false;

  scriptrecord_active             = false;
  scriptrecord_timed              = false;
  scriptrecord_appselected        = false;
  scriptrecord_targetactivewas    = false;
  scriptrecord_mousewasdown       = false;
  scriptrecord_rbuttonwasdown     = false;
  scriptrecord_hotkeybusy         = false;
  scriptrecord_windowhandle       = NULL;
  scriptrecord_steptimer          = NULL;
  scriptrecord_sessionindex       = 1;
  scriptrecord_timedsessionindex  = 1;
  scriptrecord_nextbitmapindex    = 1;
  scriptrecord_filesequence       = 1;
  scriptrecord_readymapwritten    = false;
  scriptrecord_winx               = 0;
  scriptrecord_winy               = 0;
  scriptrecord_winw               = 0;
  scriptrecord_winh               = 0;
  scriptrecord_lastcursorx        = 0;
  scriptrecord_lastcursory        = 0;
  scriptrecord_appname.Empty();
  scriptrecord_apppath.Empty();
  scriptrecord_windowtitle.Empty();
  scriptrecord_textpending.Empty();
  memset(scriptrecord_btnwasdown, 0, sizeof(scriptrecord_btnwasdown));
  memset(scriptrecord_holdtick, 0, sizeof(scriptrecord_holdtick));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_IsActive()
* @brief      ScriptRecord_IsActive
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_IsActive()
{
  return scriptrecord_active;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_GetRecordedBaseName(XSTRING& basename)
* @brief      Capture sequence prefix from CFG outputscript (default Tests_Recorded)
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_GetRecordedBaseName(XSTRING& basename)
{
  basename.Empty();

  XSTRING* outname = APPFLOW_CFG.ScriptRecord_GetOutputScript();
  if(!outname || outname->IsEmpty())
    {
      basename = NL("Tests_Recorded");
      return true;
    }

  return Test_GetBaseName(*outname, basename);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_FormatSequencedName(XSTRING& outname, XDWORD sequence)
* @brief      NameNNN.js from capture prefix + 1-based sequence
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_FormatSequencedName(XSTRING& outname, XDWORD sequence)
{
  XSTRING basename;
  if(!ScriptRecord_GetRecordedBaseName(basename)) return false;
  if(sequence < 1) sequence = 1;

  outname.Format(NL("%s%03d.js"), basename.Get(), (int)sequence);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_ResolveScriptPath(XPATH& xpath)
* @brief      assets/Tests/<base>/<base>NNN.js for current scriptrecord_filesequence
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_ResolveScriptPath(XPATH& xpath)
{
  XSTRING basename;
  if(!ScriptRecord_GetRecordedBaseName(basename)) return false;
  if(!Test_GetRootPath(basename, xpath)) return false;

  xpath.Slash_Add();

  XSTRING nameext;
  if(!ScriptRecord_FormatSequencedName(nameext, scriptrecord_filesequence)) return false;
  xpath += nameext.Get();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_FindNextFileSequence(XDWORD& outsequence)
* @brief      Next free NameNNN.js index under assets/Tests/<base>/
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_FindNextFileSequence(XDWORD& outsequence)
{
  outsequence = 1;

  XSTRING basename;
  if(!ScriptRecord_GetRecordedBaseName(basename)) return false;

  XPATH testroot;
  if(!Test_GetRootPath(basename, testroot)) return false;

  XDIR* xdir = GEN_XFACTORY.Create_Dir();
  if(!xdir) return false;

  XDWORD maxseq = 0;
  XDIRELEMENT element;
  XSTRING pattern;
  pattern.Format(NL("%s*.js"), basename.Get());

  if(xdir->FirstSearch(testroot, pattern, &element))
    {
      do
        {
          XPATH* name = element.GetNameFile();
          if(!name || name->IsEmpty()) continue;

          XSTRING nameext;
          name->GetNamefileExt(nameext);
          // Expect NameNNN.js — digits immediately after basename prefix.
          int prefixlen = (int)basename.GetSize();
          if((int)nameext.GetSize() <= prefixlen) continue;
          if(nameext.Find(basename.Get(), true) != 0) continue;

          int n = nameext.ConvertToInt(prefixlen, NULL, false);
          if(n > (int)maxseq) maxseq = (XDWORD)n;
        }
      while(xdir->NextSearch(&element));
    }

  GEN_XFACTORY.Delete_Dir(xdir);
  outsequence = maxseq + 1;
  if(outsequence < 1) outsequence = 1;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_ShouldWriteEnsureApplication()
* @brief      EnsureApplication_* only belongs in the first script of the sequence (001)
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_ShouldWriteEnsureApplication()
{
  return (scriptrecord_filesequence <= 1);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_PrepareRecordedLayout()
* @brief      Ensure Tests_Recorded layout and bind its graphics folder
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_PrepareRecordedLayout()
{
  XSTRING basename;
  if(!ScriptRecord_GetRecordedBaseName(basename)) return false;
  if(!Test_EnsureLayout(basename)) return false;
  return Test_BindGraphics(basename);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void ACTIONSCRIPTQA::ScriptRecord_Print(XCHAR* mask, ...)
* @brief      ScriptRecord_Print
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
void ACTIONSCRIPTQA::ScriptRecord_Print(XCHAR* mask, ...)
{
  if(!console || !mask) return;

  XSTRING  outstring;
  va_list  arg;

  va_start(arg, mask);
  outstring.FormatArg(mask, &arg);
  va_end(arg);

  outstring.Add(NL("\n"));
  // Use Print (not Printf): the message may contain '%' from window titles / URLs.
  console->Print(outstring.Get());
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_Reset()
* @brief      ScriptRecord_Reset
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_Reset()
{
  scriptrecord_steps.DeleteContents();
  scriptrecord_steps.DeleteAll();

  scriptrecord_existinglines.DeleteContents();
  scriptrecord_existinglines.DeleteAll();

  scriptrecord_sessions.DeleteContents();
  scriptrecord_sessions.DeleteAll();

  scriptrecord_ensurekeyswritten.DeleteContents();
  scriptrecord_ensurekeyswritten.DeleteAll();

  scriptrecord_appselected        = false;
  scriptrecord_targetactivewas    = false;
  scriptrecord_mousewasdown       = false;
  scriptrecord_rbuttonwasdown     = false;
  scriptrecord_hotkeybusy         = false;
  scriptrecord_windowhandle       = NULL;
  scriptrecord_sessionindex       = 1;
  scriptrecord_timedsessionindex  = 1;
  scriptrecord_nextbitmapindex    = 1;
  // scriptrecord_filesequence kept by caller when starting a new session inside a file
  scriptrecord_readymapwritten    = false;
  scriptrecord_winx               = 0;
  scriptrecord_winy               = 0;
  scriptrecord_winw               = 0;
  scriptrecord_winh               = 0;
  scriptrecord_lastcursorx        = 0;
  scriptrecord_lastcursory        = 0;
  scriptrecord_timed              = false;
  scriptrecord_appname.Empty();
  scriptrecord_apppath.Empty();
  scriptrecord_windowtitle.Empty();
  scriptrecord_textpending.Empty();
  memset(scriptrecord_btnwasdown, 0, sizeof(scriptrecord_btnwasdown));
  memset(scriptrecord_holdtick, 0, sizeof(scriptrecord_holdtick));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_NewSessionInScript()
* @brief      F1/F2 while capturing: flush current steps into a new function, keep capturing
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_NewSessionInScript()
{
  if(!scriptrecord_active) return false;

  if(!scriptrecord_appselected)
    {
      ScriptRecord_Print(NL("[Script Rec] Select the app (click its caption) before starting another function."));
      return false;
    }

  if(scriptrecord_steps.GetSize() == 0 && scriptrecord_textpending.IsEmpty())
    {
      ScriptRecord_Print(NL("[Script Rec] No inputs in current function yet — keep capturing or F3/F4 to finish."));
      return false;
    }

  ScriptRecord_Print(NL("[Script Rec] Closing current function and starting the next in this script..."));
  ScriptRecord_FlushText(false);
  if(!ScriptRecord_WriteScript())
    {
      ScriptRecord_Print(NL("[Script Rec] ERROR writing current function — stay in capture to retry."));
      return false;
    }

  scriptrecord_steps.DeleteContents();
  scriptrecord_steps.DeleteAll();
  scriptrecord_textpending.Empty();
  ScriptRecord_PrepareExisting();

  if(scriptrecord_timed && scriptrecord_steptimer) scriptrecord_steptimer->Reset();

  ScriptRecord_Print(NL("[Script Rec] Next function %s_%03d() — F5 click-zone / F6 wait-zone / keys. F3 save, F4 discard."),
                     scriptrecord_timed ? NL("Timed") : NL("Recorded"),
                     scriptrecord_timed ? (int)scriptrecord_timedsessionindex : (int)scriptrecord_sessionindex);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_StartOrNewSession(bool timed)
* @brief      F1 (untimed) / F2 (timed): start capture or open a new function in the current script
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_StartOrNewSession(bool timed)
{
  if(scriptrecord_active)
    {
      if(scriptrecord_timed != timed)
        {
          ScriptRecord_Print(NL("[Script Rec] Capture locked in %s mode for this script — use F1/F2 same mode for a new function, or F3/F4 to finish."),
                             scriptrecord_timed ? NL("timed (F2)") : NL("standard (F1)"));
          return false;
        }

      return ScriptRecord_NewSessionInScript();
    }

  XDWORD nextseq = 1;
  ScriptRecord_FindNextFileSequence(nextseq);

  ScriptRecord_Reset();
  scriptrecord_filesequence = nextseq;
  scriptrecord_active       = true;
  scriptrecord_timed        = timed;

  if(timed)
    {
      if(!scriptrecord_steptimer)
        {
          scriptrecord_steptimer = GEN_XFACTORY.CreateTimer();
        }
      if(scriptrecord_steptimer) scriptrecord_steptimer->Reset();
    }

  ScriptRecord_PrepareRecordedLayout();
  ScriptRecord_PrepareExisting();

  XSTRING basename;
  XSTRING sequencename;
  ScriptRecord_GetRecordedBaseName(basename);
  ScriptRecord_FormatSequencedName(sequencename, scriptrecord_filesequence);

  ScriptRecord_Print(NL("[Script Rec] CAPTURE %s ON — file %s (folder Tests/%s/)."),
                     timed ? NL("TIMED (F2)") : NL("STANDARD (F1)"),
                     sequencename.Get(),
                     basename.Get());
  ScriptRecord_Print(NL("[Script Rec] 1) Click the caption of the app under test to select it."));
  ScriptRecord_Print(NL("[Script Rec] 2) F5 = zone+click capture. F6 = zone wait/assert (no click)."));
  ScriptRecord_Print(NL("[Script Rec] 3) Keys only while that app has focus OR cursor is over it (mouse moves are NOT recorded)."));
  ScriptRecord_Print(NL("[Script Rec] 4) F1/F2 again = new function in THIS script. F3 = save+close. F4 = discard+delete."));
  if(scriptrecord_filesequence <= 1)
    {
      ScriptRecord_Print(NL("[Script Rec] First script of sequence: EnsureApplication_* will be the launch entry."));
    }
   else
    {
      ScriptRecord_Print(NL("[Script Rec] Continuation script: EnsureApplication_* is NOT rewritten (use 001 to launch)."));
    }
  ScriptRecord_Print(NL("[Script Rec] Session %s_%03d(), next bitmap index %d."),
                     timed ? NL("Timed") : NL("Recorded"),
                     timed ? (int)scriptrecord_timedsessionindex : (int)scriptrecord_sessionindex,
                     (int)scriptrecord_nextbitmapindex);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_EraseCurrentScriptFile()
* @brief      Delete the in-progress NameNNN.js (+ .tmp) for F4 discard
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_EraseCurrentScriptFile()
{
  XPATH xpath;
  if(!ScriptRecord_ResolveScriptPath(xpath)) return false;

  XPATH xpathtmp;
  xpathtmp = xpath.Get();
  xpathtmp.Add(NL(".tmp"));

  XFILE* xfile = GEN_XFACTORY.Create_File();
  if(!xfile) return false;

  if(xfile->Exist(xpathtmp)) xfile->Erase(xpathtmp);
  if(xfile->Exist(xpath))
    {
      xfile->Erase(xpath);
      ScriptRecord_Print(NL("[Script Rec] Discarded script file: %s"), xpath.Get());
    }

  GEN_XFACTORY.Delete_File(xfile);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_FinishSave()
* @brief      F3 / ESC: write current capture script and leave capture mode
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_FinishSave()
{
  if(!scriptrecord_active) return false;

  if(scriptrecord_appselected)
    {
      ScriptRecord_FlushText(false);
      // Timed capture: if a direction key is still held at F3, emit the matching KEYUP now.
      if(scriptrecord_timed)
        {
          static const INPBUTTON_ID kheldids[] = {
            INPBUTTON_ID_LEFT, INPBUTTON_ID_RIGHT, INPBUTTON_ID_UP, INPBUTTON_ID_DOWN,
            INPBUTTON_ID_SPACE,
            INPBUTTON_ID_RETURN, INPBUTTON_ID_INTRO, INPBUTTON_ID_TAB, INPBUTTON_ID_BACK_SPACE,
            INPBUTTON_ID_DELETE, INPBUTTON_ID_HOME, INPBUTTON_ID_END, INPBUTTON_ID_PAGE_UP,
            INPBUTTON_ID_PAGE_DOWN, INPBUTTON_ID_INSERT
          };
          static const XCHAR* kheldlits[] = {
            NL("LEFT ARROW"), NL("RIGHT ARROW"), NL("UP ARROW"), NL("DOWN ARROW"),
            NL("SPACEBAR"),
            NL("ENTER"), NL("ENTER"), NL("TAB"), NL("BACKSPACE"),
            NL("DEL"), NL("HOME"), NL("END"), NL("PAGE UP"),
            NL("PAGE DOWN"), NL("INS")
          };
          for(XDWORD hi = 0; hi < (sizeof(kheldids)/sizeof(kheldids[0])); hi++)
            {
              int id = (int)kheldids[hi];
              if(id > 0 && id < (int)INPBUTTON_ID_LAST && scriptrecord_btnwasdown[id])
                {
                  ScriptRecord_AddKeyEdge((XCHAR*)kheldlits[hi], false, id);
                  scriptrecord_btnwasdown[id] = false;
                }
            }
        }
      // Re-read live HWND geometry at save time (user may have moved/resized after SelectApp).
      ScriptRecord_RefreshCapturedGeometry();
      if(scriptrecord_steps.GetSize() || scriptrecord_sessions.GetSize())
        {
          if(ScriptRecord_WriteScript())
            {
              XSTRING sequencename;
              ScriptRecord_FormatSequencedName(sequencename, scriptrecord_filesequence);
              ScriptRecord_Print(NL("[Script Rec] Saved %s — capture closed."), sequencename.Get());
            }
           else
            {
              ScriptRecord_Print(NL("[Script Rec] ERROR writing script — capture closed anyway."));
            }
        }
       else
        {
          ScriptRecord_Print(NL("[Script Rec] Nothing to save (no steps) — capture closed."));
          ScriptRecord_EraseCurrentScriptFile();
        }
    }
   else
    {
      ScriptRecord_Print(NL("[Script Rec] No app selected — capture closed without script."));
      ScriptRecord_EraseCurrentScriptFile();
    }

  scriptrecord_active = false;
  scriptrecord_timed  = false;
  ScriptRecord_ReleaseAfterRecord();
  ScriptRecord_Print(NL("[Script Rec] Ready — Space = ini scripts, F8 = capture sequence Name001..N."));
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_FinishDiscard()
* @brief      F4: abandon current capture and delete its NameNNN.js
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_FinishDiscard()
{
  if(!scriptrecord_active) return false;

  ScriptRecord_EraseCurrentScriptFile();
  scriptrecord_active = false;
  scriptrecord_timed  = false;
  ScriptRecord_ReleaseAfterRecord();
  ScriptRecord_Print(NL("[Script Rec] Capture discarded. Ready — Space / F8."));
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_ReleaseAfterRecord()
* @brief      Drop every recorder/script resource so Space can run without restarting ASQ.
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_ReleaseAfterRecord()
{
  XPATH xpath;
  XPATH xpathtmp;
  bool  haverecordedpath = ScriptRecord_ResolveScriptPath(xpath);

  ScriptRecord_Reset();
  Test_RestoreDefaultGraphics();

  #ifdef SCRIPT_CACHE_ACTIVE
  GEN_SCRIPT_CACHE.Cache_DelAll();
  #endif

  // Leftover atomic-write temp must not linger / confuse subsequent Load.
  if(haverecordedpath)
    {
      xpathtmp = xpath.Get();
      xpathtmp.Add(NL(".tmp"));

      XFILE* xfile = GEN_XFACTORY.Create_File();
      if(xfile)
        {
          if(xfile->Exist(xpathtmp))
            {
              xfile->Erase(xpathtmp);
              ScriptRecord_Print(NL("[Script Rec] Removed leftover temp write: %s"), xpathtmp.Get());
            }

          // Touch-open the final .js to prove it is readable before Space.
          if(xfile->Exist(xpath))
            {
              if(xfile->Open(xpath, true))
                {
                  XQWORD size = xfile->GetSize();
                  xfile->Close();
                  ScriptRecord_Print(NL("[Script Rec] On-disk script ready (%llu bytes): %s"), (unsigned long long)size, xpath.Get());
                }
               else
                {
                  ScriptRecord_Print(NL("[Script Rec] WARNING: recorded script exists but cannot open yet: %s"), xpath.Get());
                }
            }
          GEN_XFACTORY.Delete_File(xfile);
        }

      #ifdef SCRIPT_CACHE_ACTIVE
      {
        XPATH cachepath = xpath;
        cachepath.Slash_Normalize(false);
        GEN_SCRIPT_CACHE.Cache_Del(GEN_SCRIPT_CACHE.GenerateID(cachepath));
        cachepath = xpath;
        cachepath.Slash_Normalize(true);
        GEN_SCRIPT_CACHE.Cache_Del(GEN_SCRIPT_CACHE.GenerateID(cachepath));
      }
      #endif
    }

  scriptrecord_hotkeybusy = false;
  memset(scriptrecord_btnwasdown, 0, sizeof(scriptrecord_btnwasdown));
  memset(scriptrecord_holdtick, 0, sizeof(scriptrecord_holdtick));

  // Recording / InpSim steals console focus; restore so Space reaches KeyValidSecuences.
  if(console) console->Set_Focus();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_ExecCaptureSequence()
* @brief      F8: run Name001.js .. NameNNN.js in order under Tests/<base>/
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_ExecCaptureSequence()
{
  if(scriptrecord_active)
    {
      ScriptRecord_Print(NL("[Tests Exec] Capture is ON — F3/F4 first."));
      return false;
    }

  // Inherit into child kingsquest.exe: fixed srand + hold.key walking (ASQ SendInput
  // holds must stop ego on keyup — otherwise first-screen moat deaths).
  if(!getenv("KINGSQUEST_RAND_SEED") || !getenv("KINGSQUEST_RAND_SEED")[0])
    {
      #ifdef WINDOWS
      _putenv_s("KINGSQUEST_RAND_SEED", "42");
      #else
      setenv("KINGSQUEST_RAND_SEED", "42", 0);
      #endif
      ScriptRecord_Print(NL("[Tests Exec] KINGSQUEST_RAND_SEED=42 (deterministic AGI rand for F8)."));
    }
  #ifdef WINDOWS
  _putenv_s("KINGSQUEST_HOLD_KEY", "1");
  #else
  setenv("KINGSQUEST_HOLD_KEY", "1", 1);
  #endif
  ScriptRecord_Print(NL("[Tests Exec] KINGSQUEST_HOLD_KEY=1 (press-and-hold ego for replay walks)."));

  XSTRING basename;
  if(!ScriptRecord_GetRecordedBaseName(basename)) return false;

  XPATH testroot;
  if(!Test_GetRootPath(basename, testroot)) return false;

  XDIR* xdir = GEN_XFACTORY.Create_Dir();
  if(!xdir) return false;

  XVECTOR<XDWORD> sequences;
  XDIRELEMENT element;
  XSTRING pattern;
  pattern.Format(NL("%s*.js"), basename.Get());

  if(xdir->FirstSearch(testroot, pattern, &element))
    {
      do
        {
          XPATH* name = element.GetNameFile();
          if(!name || name->IsEmpty()) continue;

          XSTRING nameext;
          name->GetNamefileExt(nameext);
          int prefixlen = (int)basename.GetSize();
          if((int)nameext.GetSize() <= prefixlen) continue;
          if(nameext.Find(basename.Get(), true) != 0) continue;

          int n = nameext.ConvertToInt(prefixlen, NULL, false);
          if(n <= 0) continue;

          bool found = false;
          for(XDWORD c=0; c<sequences.GetSize(); c++)
            {
              if(sequences.Get(c) == (XDWORD)n) { found = true; break; }
            }
          if(!found) sequences.Add((XDWORD)n);
        }
      while(xdir->NextSearch(&element));
    }

  GEN_XFACTORY.Delete_Dir(xdir);

  // Simple ascending sort (few files).
  for(XDWORD i=0; i<sequences.GetSize(); i++)
    {
      for(XDWORD j=i+1; j<sequences.GetSize(); j++)
        {
          if(sequences.Get(j) < sequences.Get(i))
            {
              XDWORD a = sequences.Get(i);
              XDWORD b = sequences.Get(j);
              sequences.Set(i, b);
              sequences.Set(j, a);
            }
        }
    }

  if(!sequences.GetSize())
    {
      ScriptRecord_Print(NL("[Tests Exec] No capture scripts found under Tests/%s/ (%s001.js ...)."), basename.Get(), basename.Get());
      return false;
    }

  ScriptRecord_Print(NL("[Tests Exec] F8 capture sequence: %d script(s) in Tests/%s/"), (int)sequences.GetSize(), basename.Get());

  void* inputfocus = NULL;
  if(console) console->Get_InputFocus(inputfocus);

  // Do NOT Minimize before the script: SW_MINIMIZE transfers foreground to a random
  // window and Windows then blocks ASQ from SetForegroundWindow/Set_Geometry on the
  // target. Stay foreground through EnsureApplication/ApplyWindowLayout; the script's
  // Screen_SetFocus then hands input to the app. Push the console behind without
  // changing activation so it does not cover the target.
  #ifdef WINDOWS
  {
    HWND hconsole = GetConsoleWindow();
    if(hconsole)
      {
        SetWindowPos(hconsole, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
      }
  }
  #endif
  GEN_XSLEEP.MilliSeconds(150);

  #ifdef SCRIPT_CACHE_ACTIVE
  GEN_SCRIPT_CACHE.Cache_DelAll();
  #endif

  bool ok = true;
  for(XDWORD c=0; c<sequences.GetSize(); c++)
    {
      XSTRING entry;
      ScriptRecord_FormatSequencedName(entry, sequences.Get(c));
      ScriptRecord_Print(NL("[Tests Exec] Running capture script %s"), entry.Get());
      if(!Test_LoadAndRun(entry)) ok = false;
    }

  Test_RestoreDefaultGraphics();
  if(console)
    {
      if(inputfocus) console->Set_InputFocus(inputfocus);
                else console->Set_Focus();
    }

  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_EnsureInputDevices()
* @brief      Create mouse/keyboard INP devices for console recording (no GRPSCREEN owner).
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_EnsureInputDevices()
{
  if(!GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_MOUSE))
    {
      INPDEVICE* mouse = INPFACTORY::GetInstance().CreateDevice(INPDEVICE_TYPE_MOUSE, NULL);
      if(mouse) GEN_INPMANAGER.AddDevice(mouse);
    }

  if(!GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_KEYBOARD))
    {
      INPDEVICE* keyboard = INPFACTORY::GetInstance().CreateDevice(INPDEVICE_TYPE_KEYBOARD, NULL);
      if(keyboard) GEN_INPMANAGER.AddDevice(keyboard);
    }

  return (GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_MOUSE) != NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_IsTargetInteractionActive(int cursorx, int cursory, bool havecursor)
* @brief      True when target app has WM focus or the desktop cursor is over that window (F1/F4 gate).
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_IsTargetInteractionActive(int cursorx, int cursory, bool havecursor)
{
  if(!scriptrecord_appselected || !scriptrecord_windowhandle) return false;

  #ifdef WINDOWS
  HWND target = (HWND)scriptrecord_windowhandle;
  if(!IsWindow(target) || !IsWindowVisible(target)) return false;

  HWND foreground = GetForegroundWindow();
  if(foreground)
    {
      if((foreground == target) || IsChild(target, foreground)) return true;
      HWND root = GetAncestor(foreground, GA_ROOT);
      if(root == target) return true;
    }

  if(havecursor)
    {
      POINT pt;
      pt.x = cursorx;
      pt.y = cursory;
      HWND under = WindowFromPoint(pt);
      if(under)
        {
          if((under == target) || IsChild(target, under)) return true;
          HWND root = GetAncestor(under, GA_ROOT);
          if(root == target) return true;
        }
    }

  return false;
  #else
  // Non-Windows: cursor-over via FindWindowAtPoint handle match.
  if(!havecursor) return false;
  XPROCESS process;
  if(!GEN_XPROCESSMANAGER.Application_FindWindowAtPoint(cursorx, cursory, process)) return false;
  return (process.GetWindowHandle() == scriptrecord_windowhandle);
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_Update()
* @brief      ScriptRecord_Update — LMB selects app; F5 click-zone; F6 wait-zone; F2 mode mouse moves.
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_Update()
{
  if(!ScriptRecord_EnsureInputDevices()) return false;

  INPDEVICE* mouse = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_MOUSE);
  if(!mouse) return false;

  bool ldown = false;
  INPBUTTON* lbtn = mouse->GetButton(INPBUTTON_ID_MOUSE_LEFT);
  if(lbtn) ldown = lbtn->IsPressed();

  int  cursorx = 0;
  int  cursory = 0;
  bool havecursor = false;

  {
    GRPSCREEN* cursorscreen = GEN_GRPFACTORY.CreateScreen();
    if(cursorscreen)
      {
        havecursor = cursorscreen->GetCursorDesktopPosition(cursorx, cursory);
        GEN_GRPFACTORY.DeleteScreen(cursorscreen);
      }
  }

  // Left click only selects the target app (not capture — that is F2/F3).
  if(!scriptrecord_hotkeybusy && ldown && !scriptrecord_mousewasdown && havecursor && !scriptrecord_appselected)
    {
      ScriptRecord_SelectApp(cursorx, cursory);
    }

  scriptrecord_mousewasdown = ldown;

  if(scriptrecord_appselected)
    {
      bool targetactive = ScriptRecord_IsTargetInteractionActive(cursorx, cursory, havecursor);

      bool holdopen = ScriptRecord_AnyKeyEdgeHeld();

      if(targetactive != scriptrecord_targetactivewas)
        {
          if(targetactive)
            {
              ScriptRecord_Print(NL("[Script Rec] Target ACTIVE — recording keys/moves (focus or cursor on app)."));
            }
           else
            {
              ScriptRecord_Print(NL("[Script Rec] Target PAUSED — focus the app or move the cursor over it."));
              // Idle gaps outside the target must not inflate delayms. Open holds must
              // keep running (KQ walk) — never Reset/clear mid-keydown or F8 truncates.
              if(!holdopen)
                {
                  if(scriptrecord_timed && scriptrecord_steptimer) scriptrecord_steptimer->Reset();
                  memset(scriptrecord_btnwasdown, 0, sizeof(scriptrecord_btnwasdown));
                  memset(scriptrecord_holdtick, 0, sizeof(scriptrecord_holdtick));
                }
               else
                {
                  // Keep steptimer + holdtick; console focus steal must not truncate walk holds.
                }
            }
          scriptrecord_targetactivewas = targetactive;
        }

      if(targetactive)
        {
          INPDEVICE* keyboard = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_KEYBOARD);
          if(keyboard)
            {
              INPBUTTON* f5btn = keyboard->GetButton(INPBUTTON_ID_F5);
              INPBUTTON* f6btn = keyboard->GetButton(INPBUTTON_ID_F6);
              bool f5down = (f5btn && f5btn->IsPressed());
              bool f6down = (f6btn && f6btn->IsPressed());

              if(!scriptrecord_hotkeybusy)
                {
                  if(f5down && !scriptrecord_btnwasdown[INPBUTTON_ID_F5])
                    {
                      ScriptRecord_HotkeyCapture(ACTIONSCRIPTQA_SCRIPTRECORD_STEP_CLICK);
                    }
                   else if(f6down && !scriptrecord_btnwasdown[INPBUTTON_ID_F6])
                    {
                      ScriptRecord_HotkeyCapture(ACTIONSCRIPTQA_SCRIPTRECORD_STEP_WAIT);
                    }
                }

              // Keep F5/F6 edge state even if a capture held the key for hundreds of ms.
              scriptrecord_btnwasdown[INPBUTTON_ID_F5] = f5down;
              scriptrecord_btnwasdown[INPBUTTON_ID_F6] = f6down;
            }

          if(!scriptrecord_hotkeybusy)
            {
              ScriptRecord_UpdateKeys(false);
            }

          // Mouse moves are NOT recorded. Pointer motion only happens for:
          // - first LMB on caption (SelectApp), and F5/F6 zone capture parking.
        }
       else if(holdopen && !scriptrecord_hotkeybusy)
        {
          // Finish the in-flight keyup with real duration; ignore new keydowns.
          ScriptRecord_UpdateKeys(true);
        }
       else if(scriptrecord_timed && scriptrecord_steptimer)
        {
          // Keep delay clock frozen while paused outside the target (no open hold).
          scriptrecord_steptimer->Reset();
        }
    }

  if(havecursor)
    {
      scriptrecord_lastcursorx = cursorx;
      scriptrecord_lastcursory = cursory;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void ACTIONSCRIPTQA::ScriptRecord_EscapeForJS(XSTRING& source, XSTRING& target)
* @brief      Escape a string for embedding in a JavaScript double-quoted literal
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
void ACTIONSCRIPTQA::ScriptRecord_EscapeForJS(XSTRING& source, XSTRING& target)
{
  target.Empty();

  for(XDWORD c=0; c<source.GetSize(); c++)
    {
      XCHAR ch = source.Get()[c];
      switch(ch)
        {
          case _C('\\') : target.Add(NL("\\\\")); break;
          case _C('\"') : target.Add(NL("\\\"")); break;
          case _C('\n') : target.Add(NL("\\n"));  break;
          case _C('\r') : target.Add(NL("\\r"));  break;
          case _C('\t') : target.Add(NL("\\t"));  break;
          // '%' must not reach XSTRING::Format / Printf masks (FormatArg can hang on "%...").
          case _C('%')  : target.Add(NL("_"));    break;
                default  : target.Add(ch);          break;
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_FlushText()
* @brief      Flush pending typed characters as a text step
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_FlushText(bool writescript)
{
  if(scriptrecord_textpending.IsEmpty()) return true;

  ACTIONSCRIPTQA_SCRIPTRECORD_STEP* step = GEN_NEW ACTIONSCRIPTQA_SCRIPTRECORD_STEP();
  if(!step) return false;

  step->type    = ACTIONSCRIPTQA_SCRIPTRECORD_STEP_TEXT;
  step->delayms = ScriptRecord_TakeDelayMs();
  step->text    = scriptrecord_textpending;
  scriptrecord_steps.Add(step);

  ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_STEP_TEXT_CHARS), (int)scriptrecord_steps.GetSize(), scriptrecord_textpending.Get(), (int)scriptrecord_textpending.GetSize());
  scriptrecord_textpending.Empty();
  if(writescript) ScriptRecord_WriteScript();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_AddKeyLiteral(XCHAR* literal)
* @brief      Append a special-key step (ENTER, TAB, ...)
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_AddKeyLiteral(XCHAR* literal)
{
  if(!literal || !literal[0]) return false;

  ScriptRecord_FlushText();

  ACTIONSCRIPTQA_SCRIPTRECORD_STEP* step = GEN_NEW ACTIONSCRIPTQA_SCRIPTRECORD_STEP();
  if(!step) return false;

  step->type    = ACTIONSCRIPTQA_SCRIPTRECORD_STEP_KEY;
  step->delayms = ScriptRecord_TakeDelayMs();
  step->text    = literal;
  scriptrecord_steps.Add(step);

  ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_STEP_KEY), (int)scriptrecord_steps.GetSize(), literal);
  if(scriptrecord_timed && step->delayms)
    {
      ScriptRecord_Print(NL("[Script Rec]   delayms=%d"), (int)step->delayms);
    }
  ScriptRecord_WriteScript();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XQWORD ACTIONSCRIPTQA::ScriptRecord_NowMs()
* @brief      Monotonic ms for hold timing (immune to steptimer pause/reset in the main loop).
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
XQWORD ACTIONSCRIPTQA::ScriptRecord_NowMs()
{
  #ifdef WINDOWS
  return (XQWORD)GetTickCount64();
  #else
  if(scriptrecord_steptimer) return (XQWORD)scriptrecord_steptimer->GetMeasureMilliSeconds();
  return 0;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_AddKeyEdge(XCHAR* literal, bool keydown, int buttonid)
* @brief      F2 timed: record keydown or keyup so holds (KQ walking) replay with real duration
* @ingroup
*
* @param[in]  buttonid : INPBUTTON_ID for independent hold clock (-1 = steptimer only).
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_AddKeyEdge(XCHAR* literal, bool keydown, int buttonid)
{
  if(!literal || !literal[0]) return false;

  ScriptRecord_FlushText(false);

  ACTIONSCRIPTQA_SCRIPTRECORD_STEP* step = GEN_NEW ACTIONSCRIPTQA_SCRIPTRECORD_STEP();
  if(!step) return false;

  step->type = keydown ? ACTIONSCRIPTQA_SCRIPTRECORD_STEP_KEYDOWN : ACTIONSCRIPTQA_SCRIPTRECORD_STEP_KEYUP;

  // Keydown delayms = gap since previous step (steptimer). Keyup delayms = true hold
  // from an independent tick so main-loop pause/reset / console Print cannot truncate it.
  if(keydown)
    {
      step->delayms = ScriptRecord_TakeDelayMs();
      if((buttonid > 0) && (buttonid < (int)INPBUTTON_ID_LAST))
        {
          scriptrecord_holdtick[buttonid] = ScriptRecord_NowMs();
        }
    }
   else
    {
      XDWORD holdms = 0;
      if((buttonid > 0) && (buttonid < (int)INPBUTTON_ID_LAST) && scriptrecord_holdtick[buttonid])
        {
          XQWORD now = ScriptRecord_NowMs();
          XQWORD start = scriptrecord_holdtick[buttonid];
          if(now >= start) holdms = (XDWORD)(now - start);
          scriptrecord_holdtick[buttonid] = 0;
        }
       else
        {
          holdms = ScriptRecord_TakeDelayMs();
        }
      step->delayms = holdms;
      // Resync gap clock at keyup so the next keydown gap starts now (not mid-hold).
      if(scriptrecord_timed && scriptrecord_steptimer) scriptrecord_steptimer->Reset();
    }

  step->text = literal;
  scriptrecord_steps.Add(step);

  // Log keyup only: console Print can activate Windows Terminal and steal focus mid-hold.
  if(!keydown)
    {
      ScriptRecord_Print(NL("[Script Rec] Step %d KEYUP %s (holdms=%d)"),
                         (int)scriptrecord_steps.GetSize(),
                         literal,
                         (int)step->delayms);
    }
  // Do NOT WriteScript here: disk flush blocks AppProc_Update for ~1s and truncates
  // measured hold duration (KQ walking falls in the moat on replay). Persist on F3.

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD ACTIONSCRIPTQA::ScriptRecord_TakeDelayMs()
* @brief      Consume elapsed wall-clock ms since last step (F4 timed only)
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD ACTIONSCRIPTQA::ScriptRecord_TakeDelayMs()
{
  if(!scriptrecord_timed || !scriptrecord_steptimer) return 0;

  XDWORD ms = (XDWORD)scriptrecord_steptimer->GetMeasureMilliSeconds();
  scriptrecord_steptimer->Reset();
  return ms;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_AddMove(int screenx, int screeny)
* @brief      F4: append a mouse-move step in outer-window layout coords
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_AddMove(int screenx, int screeny)
{
  if(!scriptrecord_timed || !scriptrecord_appselected) return false;

  // Do not rewrite .js from move samples (including pending-text flush).
  ScriptRecord_FlushText(false);

  int winx = scriptrecord_winx;
  int winy = scriptrecord_winy;
  if(scriptrecord_windowhandle)
    {
      GRPSCREEN* geoscreen = GEN_GRPFACTORY.CreateScreen();
      if(geoscreen)
        {
          geoscreen->SetHandle(scriptrecord_windowhandle);
          int posx = 0;
          int posy = 0;
          if(geoscreen->Get_Position(posx, posy))
            {
              winx = posx;
              winy = posy;
            }
          GEN_GRPFACTORY.DeleteScreen(geoscreen);
        }
    }

  ACTIONSCRIPTQA_SCRIPTRECORD_STEP* step = GEN_NEW ACTIONSCRIPTQA_SCRIPTRECORD_STEP();
  if(!step) return false;

  step->type     = ACTIONSCRIPTQA_SCRIPTRECORD_STEP_MOVE;
  step->delayms  = ScriptRecord_TakeDelayMs();
  step->layoutx  = screenx - winx;
  step->layouty  = screeny - winy;
  scriptrecord_steps.Add(step);

  // Do not rewrite the .js on every mouse sample: SetSize(0) mid-write left truncated
  // scripts (SyntaxError end of input). Persist on click/key/finish instead.
  ScriptRecord_Print(NL("[Script Rec] Step %d MOVE layout %d,%d (delayms=%d)"),
                     (int)scriptrecord_steps.GetSize(), step->layoutx, step->layouty, (int)step->delayms);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_AnyKeyEdgeHeld()
* @brief      True when an F2 keydown is still open (keyup not recorded yet).
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_AnyKeyEdgeHeld()
{
  static const INPBUTTON_ID kheldids[] = {
    INPBUTTON_ID_LEFT, INPBUTTON_ID_RIGHT, INPBUTTON_ID_UP, INPBUTTON_ID_DOWN,
    INPBUTTON_ID_SPACE,
    INPBUTTON_ID_RETURN, INPBUTTON_ID_INTRO, INPBUTTON_ID_TAB, INPBUTTON_ID_BACK_SPACE,
    INPBUTTON_ID_DELETE, INPBUTTON_ID_HOME, INPBUTTON_ID_END, INPBUTTON_ID_PAGE_UP,
    INPBUTTON_ID_PAGE_DOWN, INPBUTTON_ID_INSERT
  };

  for(XDWORD hi = 0; hi < (sizeof(kheldids)/sizeof(kheldids[0])); hi++)
    {
      int id = (int)kheldids[hi];
      if(id > 0 && id < (int)INPBUTTON_ID_LAST && scriptrecord_btnwasdown[id]) return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_UpdateKeys(bool holdsonly)
* @brief      Poll keyboard edges via INPDEVICE (specials + layout Unicode text).
* @ingroup
*
* @param[in]  holdsonly : if true, only emit keyups for keys already down (paused target).
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_UpdateKeys(bool holdsonly)
{
  if(!scriptrecord_appselected) return false;
  if(!ScriptRecord_EnsureInputDevices()) return false;

  INPDEVICE* keyboard = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_KEYBOARD);
  if(!keyboard) return false;

  bool shift = false;
  INPBUTTON* shiftr = keyboard->GetButton(INPBUTTON_ID_SHIFT_RIGHT);
  INPBUTTON* shiftl = keyboard->GetButton(INPBUTTON_ID_SHIFT_LEFT);
  if(shiftr && shiftr->IsPressed()) shift = true;
  if(shiftl && shiftl->IsPressed()) shift = true;

  for(int id = (int)INPBUTTON_ID_NOBUTTON + 1; id < (int)INPBUTTON_ID_LAST; id++)
    {
      // Skip mouse / console recorder controls / pure modifiers.
      if((id == (int)INPBUTTON_ID_MOUSE_LEFT)   ||
         (id == (int)INPBUTTON_ID_MOUSE_RIGHT)  ||
         (id == (int)INPBUTTON_ID_MOUSE_MIDDLE) ||
         (id == (int)INPBUTTON_ID_SHIFT_LEFT)   ||
         (id == (int)INPBUTTON_ID_SHIFT_RIGHT)  ||
         (id == (int)INPBUTTON_ID_CONTROL_LEFT) ||
         (id == (int)INPBUTTON_ID_CONTROL_RIGHT)||
         (id == (int)INPBUTTON_ID_ALT_LEFT)     ||
         (id == (int)INPBUTTON_ID_ALT_RIGHT)    ||
         (id == (int)INPBUTTON_ID_LWIN)         ||
         (id == (int)INPBUTTON_ID_RWIN)         ||
         (id == (int)INPBUTTON_ID_CAPS_LOCK)    ||
         (id == (int)INPBUTTON_ID_NUMLOCK)      ||
         (id == (int)INPBUTTON_ID_SCROLL_LOCK)  ||
         (id == (int)INPBUTTON_ID_ESCAPE)       ||
         ((id >= (int)INPBUTTON_ID_F1) && (id <= (int)INPBUTTON_ID_F12)))
        {
          if(holdsonly) continue;
          INPBUTTON* skipbtn = keyboard->GetButton((INPBUTTON_ID)id);
          scriptrecord_btnwasdown[id] = (skipbtn && skipbtn->IsPressed());
          continue;
        }

      INPBUTTON* button = keyboard->GetButton((INPBUTTON_ID)id);
      if(!button) continue;

      bool down = button->IsPressed();
      bool was  = scriptrecord_btnwasdown[id];

      // Paused target: finish open holds only — do not start new keydowns.
      if(holdsonly && !was)
        {
          continue;
        }

      scriptrecord_btnwasdown[id] = down;

      XCHAR* literal = NULL;
      switch(id)
        {
          case INPBUTTON_ID_RETURN    :
          case INPBUTTON_ID_INTRO     : literal = NL("ENTER");       break;
          case INPBUTTON_ID_TAB       : literal = NL("TAB");         break;
          case INPBUTTON_ID_BACK_SPACE: literal = NL("BACKSPACE");   break;
          case INPBUTTON_ID_DELETE    : literal = NL("DEL");         break;
          case INPBUTTON_ID_LEFT      : literal = NL("LEFT ARROW");  break;
          case INPBUTTON_ID_RIGHT     : literal = NL("RIGHT ARROW"); break;
          case INPBUTTON_ID_UP        : literal = NL("UP ARROW");    break;
          case INPBUTTON_ID_DOWN      : literal = NL("DOWN ARROW");  break;
          case INPBUTTON_ID_SPACE     : literal = NL("SPACEBAR");    break;
          case INPBUTTON_ID_HOME      : literal = NL("HOME");        break;
          case INPBUTTON_ID_END       : literal = NL("END");         break;
          case INPBUTTON_ID_PAGE_UP   : literal = NL("PAGE UP");     break;
          case INPBUTTON_ID_PAGE_DOWN : literal = NL("PAGE DOWN");   break;
          case INPBUTTON_ID_INSERT    : literal = NL("INS");         break;
                              default : break;
        }

      // F2 timed: keydown + keyup edges preserve hold duration (KQ walking).
      // F1 standard: one tap on keydown only.
      if(literal)
        {
          if(scriptrecord_timed)
            {
              if(down && !was && !holdsonly) ScriptRecord_AddKeyEdge(literal, true, id);
              else if(!down && was) ScriptRecord_AddKeyEdge(literal, false, id);
            }
           else if(down && !was && !holdsonly)
            {
              ScriptRecord_AddKeyLiteral(literal);
            }
          continue;
        }

      if(holdsonly) continue;
      if(!(down && !was)) continue;

      XSTRING translated;
      if(keyboard->TranslateButtonToUnicode(button, translated) && !translated.IsEmpty())
        {
          // Skip pure control codes from layout translation (keep printable + tab).
          bool hasprintable = false;
          for(XDWORD c=0; c<translated.GetSize(); c++)
            {
              XCHAR ch = translated.Get()[c];
              if((ch >= 32) || (ch == 9))
                {
                  hasprintable = true;
                  break;
                }
            }
          if(!hasprintable) continue;

          // F2 timed: flush each char immediately so its delayms is the gap before THIS
          // key — do NOT WriteScript here (disk flush freezes AppProc_Update for ~1.5s
          // and drops subsequent characters like "open door" -> "o e d"). Persist on F3.
          if(scriptrecord_timed)
            {
              scriptrecord_textpending.Add(translated);
              ScriptRecord_FlushText(false);
            }
           else
            {
              scriptrecord_textpending.Add(translated);
            }
        }
       else
        {
          // Fallback: static CreateAllButtons symbol + Shift case-fold.
          XCHAR ch = button->GetSymbol();
          if(!ch) continue;
          if((ch >= _C('A')) && (ch <= _C('Z')) && !shift) ch = (XCHAR)(ch - _C('A') + _C('a'));
          if((ch < 32) && (ch != 9)) continue;
          if(scriptrecord_timed)
            {
              scriptrecord_textpending.Add(ch);
              ScriptRecord_FlushText(false);
            }
           else
            {
              scriptrecord_textpending.Add(ch);
            }
        }

      if(!scriptrecord_timed && !scriptrecord_textpending.IsEmpty())
        {
          // Keep buffering; flush on special key, click, or end of recording.
          ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_TYPING_CHARS), (int)scriptrecord_textpending.GetSize());
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_RefreshCapturedGeometry()
* @brief      Re-read outer position + client size from the HWND selected at capture time.
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_RefreshCapturedGeometry()
{
  if(!scriptrecord_windowhandle) return false;

  GRPSCREEN* geoscreen = GEN_GRPFACTORY.CreateScreen();
  if(!geoscreen) return false;

  geoscreen->SetHandle(scriptrecord_windowhandle);

  int posx = 0;
  int posy = 0;
  int clientw = 0;
  int clienth = 0;
  bool okpos  = geoscreen->Get_Position(posx, posy);
  bool oksize = geoscreen->GetClientSize(clientw, clienth) && (clientw > 0) && (clienth > 0);

  if(okpos)
    {
      scriptrecord_winx = posx;
      scriptrecord_winy = posy;
    }

  if(oksize)
    {
      scriptrecord_winw = clientw;
      scriptrecord_winh = clienth;
    }

  GEN_GRPFACTORY.DeleteScreen(geoscreen);

  if(okpos && oksize)
    {
      ScriptRecord_Print(NL("[Script Rec] Geometry refreshed: %d,%d client %dx%d"), scriptrecord_winx, scriptrecord_winy, scriptrecord_winw, scriptrecord_winh);
    }

  return (okpos && oksize);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_SelectApp(int screenx, int screeny)
* @brief      Identify target application from window under cursor (GEN FindWindowAtPoint).
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_SelectApp(int screenx, int screeny)
{
  XPROCESS process;

  if(!GEN_XPROCESSMANAGER.Application_FindWindowAtPoint(screenx, screeny, process))
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_NO_WINDOW_UNDER_CURSOR));
      return false;
    }

  if(!process.GetWindowHandle())
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_NO_WINDOW_UNDER_CURSOR));
      return false;
    }

  if(!process.GetName() || process.GetName()->IsEmpty())
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_CANNOT_RESOLVE_EXECUTABLE_NAME_FOR));
      return false;
    }

  if(process.GetName()->Find(APPLICATION_NAMEFILE, true) != XSTRING_NOTFOUND)
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_IGNORED_CLICK_ON_ACTIONSCRIPTQA_ITS));
      return false;
    }

  scriptrecord_windowhandle = process.GetWindowHandle();
  scriptrecord_appname      = process.GetName()->Get();
  if(process.GetPath() && !process.GetPath()->IsEmpty())
    {
      scriptrecord_apppath = process.GetPath()->Get();
    }
   else
    {
      scriptrecord_apppath = scriptrecord_appname;
    }
  ScriptRecord_PathForScript(scriptrecord_apppath);

  // Capture geometry for playback: outer desktop position + CLIENT size.
  // Screen_SetGeometry / SetPosition use outer top-left; Resize expects client WxH.
  scriptrecord_winx = 0;
  scriptrecord_winy = 0;
  scriptrecord_winw = 0;
  scriptrecord_winh = 0;
  ScriptRecord_RefreshCapturedGeometry();
  if(((scriptrecord_winw <= 0) || (scriptrecord_winh <= 0)) && process.GetWindowRect() && !process.GetWindowRect()->IsEmpty())
    {
      scriptrecord_winx = process.GetWindowRect()->x1;
      scriptrecord_winy = process.GetWindowRect()->y1;
      int border = process.GetWindowBorderWidth();
      int titleh = process.GetWindowTitleHeight();
      scriptrecord_winw = (int)process.GetWindowRect()->GetWidth()  - (border * 2);
      scriptrecord_winh = (int)process.GetWindowRect()->GetHeight() - titleh - border;
      if(scriptrecord_winw < 0) scriptrecord_winw = 0;
      if(scriptrecord_winh < 0) scriptrecord_winh = 0;
    }

  // Browsers: use a stable short title for Screen_* Find() (dynamic tab titles break matching).
  if(ScriptRecord_IsBrowserApp(scriptrecord_appname, scriptrecord_apppath))
    {
      ScriptRecord_BrowserWindowTitle(scriptrecord_appname, scriptrecord_apppath, scriptrecord_windowtitle);
    }
  else if(process.GetWindowTitle())
    {
      scriptrecord_windowtitle = process.GetWindowTitle()->Get();
      scriptrecord_windowtitle.Character_Change(_C('%'), _C('_'));
    }
  else
    {
      scriptrecord_windowtitle.Empty();
    }

  scriptrecord_appselected     = true;
  scriptrecord_targetactivewas = true; // click that selected the app implies cursor is on it

  if(scriptrecord_timed && scriptrecord_steptimer)
    {
      scriptrecord_steptimer->Reset();
    }

  // Same app / append session: refresh EnsureApplication_<app> geometry in kept
  // lines (do NOT delete the function — later WriteScript passes would otherwise
  // drop it when ensurekeyswritten still said it was already emitted).
  {
    XSTRING appkey;
    ScriptRecord_MakeAppKey(scriptrecord_appname, appkey);
    if(!ScriptRecord_UpdateEnsureGeometryInExisting(appkey, scriptrecord_winx, scriptrecord_winy, scriptrecord_winw, scriptrecord_winh))
      {
        // Not in kept lines yet (first capture for this app, or a prior broken write).
        // Clear write-pass bookkeeping so WriteScript emits EnsureApplication again.
        for(XDWORD c=0; c<scriptrecord_ensurekeyswritten.GetSize(); )
          {
            XSTRING* key = scriptrecord_ensurekeyswritten.Get(c);
            if(key && key->Compare(appkey) == 0)
              {
                scriptrecord_ensurekeyswritten.Delete(key);
                delete key;
                continue;
              }
            c++;
          }
      }
  }

  ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_APP_SELECTED), scriptrecord_appname.Get());
  ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_PATH), scriptrecord_apppath.Get());
  ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_WINDOW), scriptrecord_windowtitle.Get());
  if((scriptrecord_winw > 0) && (scriptrecord_winh > 0))
    {
      ScriptRecord_Print(NL("[Script Rec] Window geometry (pos + client size): %d,%d %dx%d"), scriptrecord_winx, scriptrecord_winy, scriptrecord_winw, scriptrecord_winh);
    }
   else
    {
      ScriptRecord_Print(NL("[Script Rec] WARNING: could not capture window geometry for playback."));
    }
  ScriptRecord_Print(NL("[Script Rec] Keys/moves/F2/F3 only while this app has focus OR the cursor is over it."));
  if(ScriptRecord_IsBrowserApp(scriptrecord_appname, scriptrecord_apppath))
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_BROWSER_DETECTED_ENSURE_WILL_USE_OP));
    }
  ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_CLICK_UI_CONTROLS_TO_CAPTURE_BITMAP));

  ScriptRecord_WriteScript();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_ParkCursorBottomRight(int& outx, int& outy)
* @brief      Desktop coords of the target window outer bottom-right (inside by 2px).
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_ParkCursorBottomRight(int& outx, int& outy)
{
  outx = 0;
  outy = 0;
  if(!scriptrecord_windowhandle) return false;

  GRPRECTINT winrect;
  bool       got = false;

  #ifdef WINDOWS
  if(IsWindow((HWND)scriptrecord_windowhandle))
    {
      RECT outer;
      if(GetWindowRect((HWND)scriptrecord_windowhandle, &outer))
        {
          winrect.x1 = outer.left;
          winrect.y1 = outer.top;
          winrect.x2 = outer.right;
          winrect.y2 = outer.bottom;
          got = true;
        }
    }
  #endif

  if(!got)
    {
      XVECTOR<XPROCESS*> applist;
      if(GEN_XPROCESSMANAGER.Application_GetRunningList(applist, true))
        {
          XPROCESS* process = ActionScriptQA_FindRunningByHandle(applist, scriptrecord_windowhandle);
          if(process && process->GetWindowRect() && !process->GetWindowRect()->IsEmpty())
            {
              winrect = (*process->GetWindowRect());
              got = true;
            }
          ActionScriptQA_FreeRunningList(applist);
        }
    }

  if(!got)
    {
      // Last resort: recorded outer pos + client size (approximate).
      if((scriptrecord_winw > 0) && (scriptrecord_winh > 0))
        {
          winrect.x1 = scriptrecord_winx;
          winrect.y1 = scriptrecord_winy;
          winrect.x2 = scriptrecord_winx + scriptrecord_winw;
          winrect.y2 = scriptrecord_winy + scriptrecord_winh;
          got = true;
        }
    }

  if(!got) return false;

  outx = winrect.x2 - 2;
  outy = winrect.y2 - 2;
  if(outx < winrect.x1) outx = winrect.x1;
  if(outy < winrect.y1) outy = winrect.y1;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_HotkeyCapture(ACTIONSCRIPTQA_SCRIPTRECORD_STEPTYPE steptype)
* @brief      F2/F3 capture: anchor cursor → park bottom-right → capture → verify (+ click on F2).
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_HotkeyCapture(ACTIONSCRIPTQA_SCRIPTRECORD_STEPTYPE steptype)
{
  if(!scriptrecord_appselected) return false;
  if((steptype != ACTIONSCRIPTQA_SCRIPTRECORD_STEP_CLICK) && (steptype != ACTIONSCRIPTQA_SCRIPTRECORD_STEP_WAIT)) return false;
  if(scriptrecord_hotkeybusy) return false;

  scriptrecord_hotkeybusy = true;

  int screenx = 0;
  int screeny = 0;
  bool havecursor = false;
  {
    GRPSCREEN* cursorscreen = GEN_GRPFACTORY.CreateScreen();
    if(cursorscreen)
      {
        havecursor = cursorscreen->GetCursorDesktopPosition(screenx, screeny);
        GEN_GRPFACTORY.DeleteScreen(cursorscreen);
      }
  }

  if(!havecursor)
    {
      ScriptRecord_Print(NL("[Script Rec] ERROR: cannot read cursor position for F2/F3 capture."));
      scriptrecord_hotkeybusy = false;
      return false;
    }

  ScriptRecord_Print(NL("[Script Rec] Hotkey %s at desktop %d,%d — parking cursor, capturing..."),
                     (steptype == ACTIONSCRIPTQA_SCRIPTRECORD_STEP_CLICK) ? NL("F2/click") : NL("F3/wait"),
                     screenx, screeny);

  int parkx = 0;
  int parky = 0;
  INPSIMULATE* sim = GEN_INPFACTORY.CreateSimulator();
  if(sim && ScriptRecord_ParkCursorBottomRight(parkx, parky))
    {
      sim->Mouse_SetPos(parkx, parky);
      GEN_XSLEEP.MilliSeconds(220);
    }
   else
    {
      ScriptRecord_Print(NL("[Script Rec] WARNING: could not park cursor at window corner; capturing with cursor in place."));
    }

  bool captured = ScriptRecord_CaptureClick(screenx, screeny, steptype);
  if(!captured)
    {
      if(sim) sim->Mouse_SetPos(screenx, screeny);
      if(sim) GEN_INPFACTORY.DeleteSimulator(sim);
      scriptrecord_hotkeybusy = false;
      return false;
    }

  ACTIONSCRIPTQA_SCRIPTRECORD_STEP* step = scriptrecord_steps.Get(scriptrecord_steps.GetSize() - 1);
  if(step)
    {
      ScriptRecord_VerifyAndAct(steptype, step->bitmapname, step->layoutx, step->layouty, screenx, screeny);
    }
   else if(sim && (steptype == ACTIONSCRIPTQA_SCRIPTRECORD_STEP_WAIT))
    {
      sim->Mouse_SetPos(screenx, screeny);
    }

  if(sim) GEN_INPFACTORY.DeleteSimulator(sim);
  scriptrecord_hotkeybusy = false;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_VerifyAndAct(ACTIONSCRIPTQA_SCRIPTRECORD_STEPTYPE steptype, ...)
* @brief      Second pass while recording: find saved bitmap; F5 clicks, F6 only asserts.
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_VerifyAndAct(ACTIONSCRIPTQA_SCRIPTRECORD_STEPTYPE steptype, XSTRING& bmpname, int layoutx, int layouty, int anchordesktopx, int anchordesktopy)
{
  if(bmpname.IsEmpty() || !scriptrecord_windowhandle) return false;

  XVECTOR<XPROCESS*> applist;
  XPROCESS*          process = NULL;
  bool               havelist = false;
  int                border   = 0;
  int                titleh   = 0;
  GRPRECTINT         winrect;

  #ifdef WINDOWS
  const bool hwndstillvalid = (scriptrecord_windowhandle && IsWindow((HWND)scriptrecord_windowhandle));
  #else
  const bool hwndstillvalid = (scriptrecord_windowhandle != NULL);
  #endif

  if(GEN_XPROCESSMANAGER.Application_GetRunningList(applist, true))
    {
      havelist = true;
      process = ActionScriptQA_FindRunningByHandle(applist, scriptrecord_windowhandle);
    }

  void* hwnd = hwndstillvalid ? scriptrecord_windowhandle
                              : (process ? process->GetWindowHandle() : scriptrecord_windowhandle);
  if(!hwnd)
    {
      if(havelist) ActionScriptQA_FreeRunningList(applist);
      ScriptRecord_Print(NL("[Script Rec] VERIFY FAIL: target window invalid for %s"), bmpname.Get());
      return false;
    }

  if(process && process->GetWindowRect())
    {
      winrect = (*process->GetWindowRect());
      border  = process->GetWindowBorderWidth();
      titleh  = process->GetWindowTitleHeight();
    }

  #ifdef WINDOWS
  {
    RECT outer;
    if(GetWindowRect((HWND)hwnd, &outer))
      {
        winrect.x1 = outer.left;
        winrect.y1 = outer.top;
        winrect.x2 = outer.right;
        winrect.y2 = outer.bottom;
      }
  }
  #endif

  GRPSCREEN* screen = GEN_GRPFACTORY.CreateScreen();
  if(!screen)
    {
      if(havelist) ActionScriptQA_FreeRunningList(applist);
      return false;
    }

  screen->SetHandle(hwnd);

  int clientw = 0;
  int clienth = 0;
  if(!screen->GetClientSize(clientw, clienth) || (clientw <= 0) || (clienth <= 0))
    {
      clientw = (int)winrect.GetWidth()  - (border * 2);
      clienth = (int)winrect.GetHeight() - titleh - border;
    }

  screen->SetWidth(clientw);
  screen->SetHeight(clienth);

  GRPBITMAP* bitmapscreen = screen->CaptureContent(NULL, hwnd);
  GEN_GRPFACTORY.DeleteScreen(screen);

  XPATH xpathbmp;
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, xpathbmp);
  xpathbmp.Slash_Add();
  xpathbmp += bmpname.Get();

  GRPBITMAPFILE bmpfile(xpathbmp);
  GRPBITMAP*    bitmapref = bmpfile.Load();

  int  foundx = 0;
  int  foundy = 0;
  bool found  = false;

  // Same defaults as generated script Screen_SetBmpFindCFG(8, 25).
  if(bitmapscreen && bitmapref)
    {
      found = bitmapscreen->FindSubBitmap(bitmapref, foundx, foundy, 8, 25);
    }

  int clickx = anchordesktopx;
  int clicky = anchordesktopy;

  if(found && bitmapref)
    {
      clickx = winrect.x1 + foundx + ((int)bitmapref->GetWidth()  / 2) + border;
      clicky = winrect.y1 + foundy + ((int)bitmapref->GetHeight() / 2) + titleh;
      ScriptRecord_Print(NL("[Script Rec] VERIFY PASS: found %s at desktop %d,%d (client %d,%d)"),
                         bmpname.Get(), clickx, clicky, foundx, foundy);
    }
   else
    {
      // Layout fallback (same idea as playback GetPosXY miss → window pos + layout).
      clickx = winrect.x1 + layoutx;
      clicky = winrect.y1 + layouty;
      ScriptRecord_Print(NL("[Script Rec] VERIFY WARN: %s not found after capture — using layout fallback %d,%d"),
                         bmpname.Get(), clickx, clicky);
    }

  if(bitmapref)    GEN_GRPFACTORY.DeleteBitmap(bitmapref);
  if(bitmapscreen) GEN_GRPFACTORY.DeleteBitmap(bitmapscreen);
  if(havelist)     ActionScriptQA_FreeRunningList(applist);

  INPSIMULATE* sim = GEN_INPFACTORY.CreateSimulator();
  if(!sim) return found;

  if(steptype == ACTIONSCRIPTQA_SCRIPTRECORD_STEP_CLICK)
    {
      sim->Mouse_Click(clickx, clicky);
      ScriptRecord_Print(NL("[Script Rec] Replay click at %d,%d"), clickx, clicky);
      GEN_XSLEEP.MilliSeconds(400);
    }
   else
    {
      // Wait step: restore cursor to the anchored point so the user can continue aiming.
      sim->Mouse_SetPos(anchordesktopx, anchordesktopy);
    }

  GEN_INPFACTORY.DeleteSimulator(sim);
  return found;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_CaptureClick(int screenx, int screeny, ACTIONSCRIPTQA_SCRIPTRECORD_STEPTYPE steptype)
* @brief      Capture bitmap around anchored desktop point: CLICK (F2) or WAIT/assert (F3)
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_CaptureClick(int screenx, int screeny, ACTIONSCRIPTQA_SCRIPTRECORD_STEPTYPE steptype)
{
  if(!scriptrecord_appselected) return false;
  if((steptype != ACTIONSCRIPTQA_SCRIPTRECORD_STEP_CLICK) && (steptype != ACTIONSCRIPTQA_SCRIPTRECORD_STEP_WAIT)) return false;

  ScriptRecord_FlushText();

  XVECTOR<XPROCESS*> applist;
  XPROCESS*          process = NULL;
  bool               havelist = false;

  // Prefer the HWND captured at SelectApp. GetRunningList only refreshes metadata (border/title).
  // Never replace a still-valid SelectApp HWND with FindByNameTitle — browsers share chrome.exe /
  // "Google Chrome" across many windows and the first match is often a blank/black frame.
  #ifdef WINDOWS
  const bool hwndstillvalid = (scriptrecord_windowhandle && IsWindow((HWND)scriptrecord_windowhandle));
  #else
  const bool hwndstillvalid = (scriptrecord_windowhandle != NULL);
  #endif

  if(GEN_XPROCESSMANAGER.Application_GetRunningList(applist, true))
    {
      havelist = true;
      process = ActionScriptQA_FindRunningByHandle(applist, scriptrecord_windowhandle);
      if(!process && !hwndstillvalid)
        {
          process = ActionScriptQA_FindRunningByNameTitle(applist, scriptrecord_appname, scriptrecord_windowtitle);
          if(process && process->GetWindowHandle())
            {
              scriptrecord_windowhandle = process->GetWindowHandle();
              ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_TARGET_WINDOW_HANDLE_REFRESHED));
            }
        }
    }
   else
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_APPLICATION_GETRUNNINGLIST_FAILED));
    }

  void* hwnd = hwndstillvalid ? scriptrecord_windowhandle
                              : (process ? process->GetWindowHandle() : scriptrecord_windowhandle);
  if(!hwnd)
    {
      if(havelist) ActionScriptQA_FreeRunningList(applist);
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_TARGET_WINDOW_NO_LONGER_VALID));
      return false;
    }
  #ifdef WINDOWS
  if(!IsWindow((HWND)hwnd))
    {
      if(havelist) ActionScriptQA_FreeRunningList(applist);
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_TARGET_WINDOW_NO_LONGER_VALID));
      return false;
    }
  #endif

  GRPRECTINT winrect;
  int        border = 0;
  int        titleh = 0;

  if(process && process->GetWindowRect())
    {
      winrect = (*process->GetWindowRect());
      border  = process->GetWindowBorderWidth();
      titleh  = process->GetWindowTitleHeight();
    }

  GRPSCREEN* screen = GEN_GRPFACTORY.CreateScreen();
  if(!screen)
    {
      if(havelist) ActionScriptQA_FreeRunningList(applist);
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_CREATESCREEN_FAILED));
      return false;
    }

  screen->SetHandle(hwnd);

  int clientw = 0;
  int clienth = 0;
  if(!screen->GetClientSize(clientw, clienth) || (clientw <= 0) || (clienth <= 0))
    {
      clientw = (int)winrect.GetWidth()  - (border * 2);
      clienth = (int)winrect.GetHeight() - titleh - border;
    }

  // CaptureContent uses client-area coordinates (same convention as Script_Lib_Screen).
  int ptclientx = 0;
  int ptclienty = 0;

  #ifdef WINDOWS
  {
    POINT pt;
    pt.x = screenx;
    pt.y = screeny;
    if(ScreenToClient((HWND)hwnd, &pt))
      {
        ptclientx = (int)pt.x;
        ptclienty = (int)pt.y;
      }
     else
      {
        ptclientx = screenx - (winrect.x1 + border);
        ptclienty = screeny - (winrect.y1 + titleh);
      }

    RECT outer;
    if(GetWindowRect((HWND)hwnd, &outer))
      {
        winrect.x1 = outer.left;
        winrect.y1 = outer.top;
        winrect.x2 = outer.right;
        winrect.y2 = outer.bottom;
      }
  }
  #else
  ptclientx = screenx - (winrect.x1 + border);
  ptclienty = screeny - (winrect.y1 + titleh);
  #endif

  if((clientw <= 0) || (clienth <= 0) ||
     (ptclientx < 0) || (ptclienty < 0) ||
     (ptclientx >= clientw) || (ptclienty >= clienth))
    {
      GEN_GRPFACTORY.DeleteScreen(screen);
      if(havelist) ActionScriptQA_FreeRunningList(applist);
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_CLICK_OUTSIDE_CLIENT_AREA_IGNORED));
      return false;
    }

  int captw = APPFLOW_CFG.ScriptRecord_GetCaptureWidth();
  int capth = APPFLOW_CFG.ScriptRecord_GetCaptureHeight();
  if(captw < 8)  captw = 8;
  if(capth < 8)  capth = 8;
  if(captw > clientw) captw = clientw;
  if(capth > clienth) capth = clienth;

  int halfw = captw / 2;
  int halfh = capth / 2;

  GRPRECTINT rect;
  rect.x1 = ptclientx - halfw;
  rect.y1 = ptclienty - halfh;

  if(rect.x1 < 0) rect.x1 = 0;
  if(rect.y1 < 0) rect.y1 = 0;
  if((rect.x1 + captw) > clientw) rect.x1 = clientw - captw;
  if((rect.y1 + capth) > clienth) rect.y1 = clienth - capth;

  rect.x2 = rect.x1 + captw;
  rect.y2 = rect.y1 + capth;

  // Layout fallback uses outer window origin (Screen_GetPosXY without bitmap).
  int layoutx = screenx - winrect.x1;
  int layouty = screeny - winrect.y1;

  screen->SetWidth(clientw);
  screen->SetHeight(clienth);

  GRPBITMAP* bitmap = screen->CaptureContent(&rect, hwnd);
  GEN_GRPFACTORY.DeleteScreen(screen);
  if(havelist) ActionScriptQA_FreeRunningList(applist);

  if(!bitmap)
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_CAPTURECONTENT_FAILED));
      return false;
    }

  XSTRING* prefix = APPFLOW_CFG.ScriptRecord_GetBitmapPrefix();
  XSTRING  bmpname;
  bmpname.Format(NL("%s%03d.png"), prefix ? prefix->Get() : NL("rec_"), (int)scriptrecord_nextbitmapindex);

  XPATH xpathbmp;
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, xpathbmp);

  XDIR* xdirgraphics = GEN_XFACTORY.Create_Dir();
  if(xdirgraphics)
    {
      if(!xdirgraphics->Exist(xpathbmp))
        {
          xdirgraphics->Make(xpathbmp, true);
        }
      GEN_XFACTORY.Delete_Dir(xdirgraphics);
    }

  xpathbmp.Slash_Add();
  xpathbmp += bmpname.Get();

  GRPBITMAPFILE bmpfile;
  bool saved = bmpfile.Save(xpathbmp, bitmap, 100);
  GEN_GRPFACTORY.DeleteBitmap(bitmap);

  if(!saved)
    {
      #ifndef GRP_BITMAP_FILE_PNG_ACTIVE
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_FAILED_TO_SAVE_PNG_SUPPORT_NOT_COMP), xpathbmp.Get());
      #else
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_FAILED_TO_SAVE), xpathbmp.Get());
      #endif
      return false;
    }

  scriptrecord_nextbitmapindex++;

  ACTIONSCRIPTQA_SCRIPTRECORD_STEP* step = GEN_NEW ACTIONSCRIPTQA_SCRIPTRECORD_STEP();
  if(!step) return false;

  step->type       = steptype;
  step->delayms    = ScriptRecord_TakeDelayMs();
  step->bitmapname = bmpname;
  step->layoutx    = layoutx;
  step->layouty    = layouty;
  scriptrecord_steps.Add(step);

  if(steptype == ACTIONSCRIPTQA_SCRIPTRECORD_STEP_WAIT)
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_STEP_WAIT_CAPT_X_ASSERT_APPEARS),
                         (int)scriptrecord_steps.GetSize(), bmpname.Get(), captw, capth);
    }
   else
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_STEP_CLICK_CAPT_X_AT_CLIENT_LAYOUT),
                         (int)scriptrecord_steps.GetSize(), bmpname.Get(), captw, capth, ptclientx, ptclienty, layoutx, layouty);
    }
  if(scriptrecord_timed && step->delayms)
    {
      ScriptRecord_Print(NL("[Script Rec]   delayms=%d"), (int)step->delayms);
    }

  if(!ScriptRecord_WriteScript())
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_WRITEALLFILE_FAILED_FOR),
                         NL("Tests_Recorded.js"));
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void ACTIONSCRIPTQA::ScriptRecord_PathForScript(XPATH& path)
* @brief      Normalize path separators to '/' for portable JS strings
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
void ACTIONSCRIPTQA::ScriptRecord_PathForScript(XPATH& path)
{
  if(!path.IsEmpty()) path.Slash_Normalize(false);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_PrepareExisting()
* @brief      Load existing record script so new sessions append Recorded_NNN
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_PrepareExisting()
{
  scriptrecord_existinglines.DeleteContents();
  scriptrecord_existinglines.DeleteAll();
  scriptrecord_sessions.DeleteContents();
  scriptrecord_sessions.DeleteAll();
  scriptrecord_ensurekeyswritten.DeleteContents();
  scriptrecord_ensurekeyswritten.DeleteAll();
  scriptrecord_sessionindex      = 1;
  scriptrecord_timedsessionindex = 1;
  scriptrecord_nextbitmapindex   = 1;
  scriptrecord_readymapwritten   = false;

  XPATH xpath;
  if(!ScriptRecord_ResolveScriptPath(xpath)) return false;

  XSTRING* prefix = APPFLOW_CFG.ScriptRecord_GetBitmapPrefix();
  XCHAR*   pref   = prefix && !prefix->IsEmpty() ? prefix->Get() : NL("rec_");
  int      prefsize = 0;
  while(pref[prefsize]) prefsize++;

  XFILETXT file;
  if(file.Open(xpath, true))
    {
      if(file.ReadAllFile())
        {
          int  mainstart   = -1;
          int  maxrecorded = 0;
          int  maxtimed    = 0;
          bool hasrecorded = false;
          bool hastimed    = false;

          for(int c=0; c<file.GetNLines(); c++)
            {
              XSTRING* line = file.GetLine(c);
              if(!line) continue;

              int  posrec   = line->Find(NL("function Recorded_"), false);
              int  postimed = line->Find(NL("function Timed_"), false);
              bool istimed  = false;
              int  posfn    = XSTRING_NOTFOUND;
              int  prefixlen = 0;

              if(posrec != XSTRING_NOTFOUND)
                {
                  posfn     = posrec;
                  prefixlen = 18; // "function Recorded_"
                  istimed   = false;
                }
              else if(postimed != XSTRING_NOTFOUND)
                {
                  posfn     = postimed;
                  prefixlen = 15; // "function Timed_"
                  istimed   = true;
                }

              if(posfn != XSTRING_NOTFOUND)
                {
                  // checkvalidchars=false: line has letters; only digits at the index matter.
                  int n = line->ConvertToInt(posfn + prefixlen, NULL, false);
                  if(n > 0)
                    {
                      if(istimed)
                        {
                          hastimed = true;
                          if(n > maxtimed) maxtimed = n;
                        }
                       else
                        {
                          hasrecorded = true;
                          if(n > maxrecorded) maxrecorded = n;
                        }

                      ACTIONSCRIPTQA_SCRIPTRECORD_SESSION* session = GEN_NEW ACTIONSCRIPTQA_SCRIPTRECORD_SESSION();
                      if(session)
                        {
                          session->id    = (XDWORD)n;
                          session->timed = istimed;

                          for(int d=c+1; d<file.GetNLines(); d++)
                            {
                              XSTRING* look = file.GetLine(d);
                              if(!look) continue;
                              if(look->Find(NL("function "), false) != XSTRING_NOTFOUND) break;

                              XSTRING value;
                              if(ScriptRecord_ParseQuotedAssign(look, NL("appname"), value))
                                {
                                  session->appname = value.Get();
                                  ScriptRecord_MakeAppKey(session->appname, session->appkey);
                                }
                              else if(ScriptRecord_ParseQuotedAssign(look, NL("apppath"), value))
                                {
                                  session->apppath = value.Get();
                                }
                              else if(ScriptRecord_ParseQuotedAssign(look, NL("windowtitle"), value))
                                {
                                  session->windowtitle = value.Get();
                                }
                              else
                                {
                                  int ivalue = 0;
                                  if(ScriptRecord_ParseIntAssign(look, NL("winx"), ivalue)) session->winx = ivalue;
                                  else if(ScriptRecord_ParseIntAssign(look, NL("winy"), ivalue)) session->winy = ivalue;
                                  else if(ScriptRecord_ParseIntAssign(look, NL("winw"), ivalue)) session->winw = ivalue;
                                  else if(ScriptRecord_ParseIntAssign(look, NL("winh"), ivalue)) session->winh = ivalue;
                                }

                              if(!session->appname.IsEmpty() && !session->apppath.IsEmpty() && !session->windowtitle.IsEmpty() &&
                                 (session->winw > 0) && (session->winh > 0))
                                break;
                            }

                          scriptrecord_sessions.Add(session);
                        }
                    }
                }

              if(mainstart < 0)
                {
                  if(line->Find(NL("function main("), false) != XSTRING_NOTFOUND)
                    {
                      mainstart = c;
                    }
                }

              int posbmp = line->Find(pref, false);
              if(posbmp != XSTRING_NOTFOUND)
                {
                  int n = line->ConvertToInt(posbmp + prefsize, NULL, false);
                  if(n >= (int)scriptrecord_nextbitmapindex)
                    {
                      scriptrecord_nextbitmapindex = (XDWORD)(n + 1);
                    }
                }
            }

          if(hasrecorded || hastimed)
            {
              int last = (mainstart >= 0) ? mainstart : file.GetNLines();
              for(int c=0; c<last; c++)
                {
                  XSTRING* line = file.GetLine(c);
                  if(!line) continue;
                  XSTRING* copy = GEN_NEW XSTRING();
                  if(!copy) continue;
                  (*copy) = line->Get();
                  scriptrecord_existinglines.Add(copy);
                }

              scriptrecord_sessionindex      = (XDWORD)(maxrecorded + 1);
              scriptrecord_timedsessionindex = (XDWORD)(maxtimed + 1);
            }
           else if(mainstart >= 0)
            {
              // Legacy single-main script: keep helpers and rename main -> Recorded_001
              for(int c=0; c<mainstart; c++)
                {
                  XSTRING* line = file.GetLine(c);
                  if(!line) continue;
                  XSTRING* copy = GEN_NEW XSTRING();
                  if(!copy) continue;
                  (*copy) = line->Get();
                  scriptrecord_existinglines.Add(copy);
                }

              XSTRING* renamed = GEN_NEW XSTRING();
              if(renamed)
                {
                  (*renamed) = NL("function Recorded_001()");
                  scriptrecord_existinglines.Add(renamed);
                }

              for(int c=mainstart+1; c<file.GetNLines(); c++)
                {
                  XSTRING* line = file.GetLine(c);
                  if(!line) continue;
                  XSTRING* copy = GEN_NEW XSTRING();
                  if(!copy) continue;
                  (*copy) = line->Get();
                  scriptrecord_existinglines.Add(copy);
                }

              ACTIONSCRIPTQA_SCRIPTRECORD_SESSION* session = GEN_NEW ACTIONSCRIPTQA_SCRIPTRECORD_SESSION();
              if(session)
                {
                  session->id = 1;
                  scriptrecord_sessions.Add(session);
                }
              scriptrecord_sessionindex = 2;
              ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_EXISTING_MAIN_MIGRATED_TO_RECORDED));
            }
           else
            {
              for(int c=0; c<file.GetNLines(); c++)
                {
                  XSTRING* line = file.GetLine(c);
                  if(!line) continue;
                  XSTRING* copy = GEN_NEW XSTRING();
                  if(!copy) continue;
                  (*copy) = line->Get();
                  scriptrecord_existinglines.Add(copy);
                }
            }

          if(scriptrecord_existinglines.GetSize())
            {
              ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_APPENDING_TO_EXISTING_SCRIPT_KEPT_L), (int)scriptrecord_existinglines.GetSize(), (int)scriptrecord_sessions.GetSize());
            }
        }

      file.Close();
    }

  // Also advance bitmap index from files already on disk.
  XPATH xpathgraphics;
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, xpathgraphics);

  XDIR* xdir = GEN_XFACTORY.Create_Dir();
  if(xdir)
    {
      XDIRELEMENT element;
      XSTRING     pattern;
      pattern.Format(NL("%s*.png"), pref);

      if(xdir->FirstSearch(xpathgraphics, pattern, &element))
        {
          do
            {
              XPATH* name = element.GetNameFile();
              if(name && !name->IsEmpty())
                {
                  int pos = name->Find(pref, false);
                  if(pos != XSTRING_NOTFOUND)
                    {
                      int n = name->ConvertToInt(pos + prefsize, NULL, false);
                      if(n >= (int)scriptrecord_nextbitmapindex)
                        {
                          scriptrecord_nextbitmapindex = (XDWORD)(n + 1);
                        }
                    }
                }
            }
          while(xdir->NextSearch(&element));
        }

      GEN_XFACTORY.Delete_Dir(xdir);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_ExistingHasHelpers()
* @brief      True if kept script lines already include evidence helpers
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_ExistingHasHelpers()
{
  for(XDWORD c=0; c<scriptrecord_existinglines.GetSize(); c++)
    {
      XSTRING* line = scriptrecord_existinglines.Get(c);
      if(!line) continue;
      if(line->Find(NL("function EvidenceStart"), false) != XSTRING_NOTFOUND) return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_ExistingHasReadyMap()
* @brief      True if kept script lines already declare __qa_application_ready
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_ExistingHasReadyMap()
{
  for(XDWORD c=0; c<scriptrecord_existinglines.GetSize(); c++)
    {
      XSTRING* line = scriptrecord_existinglines.Get(c);
      if(!line) continue;
      if(line->Find(NL("__qa_application_ready"), false) != XSTRING_NOTFOUND) return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_ExistingHasEnsureAppKey(XSTRING& appkey)
* @brief      True if EnsureApplication_<appkey> already exists in kept lines
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_ExistingHasEnsureAppKey(XSTRING& appkey)
{
  if(appkey.IsEmpty()) return false;

  XSTRING needle;
  needle.Format(NL("function EnsureApplication_%s"), appkey.Get());

  for(XDWORD c=0; c<scriptrecord_existinglines.GetSize(); c++)
    {
      XSTRING* line = scriptrecord_existinglines.Get(c);
      if(!line) continue;
      if(line->Find(needle.Get(), false) != XSTRING_NOTFOUND) return true;
    }

  for(XDWORD c=0; c<scriptrecord_ensurekeyswritten.GetSize(); c++)
    {
      XSTRING* key = scriptrecord_ensurekeyswritten.Get(c);
      if(key && key->Compare(appkey) == 0) return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_UpdateEnsureGeometryInExisting(XSTRING& appkey, int winx, int winy, int winw, int winh)
* @brief      Update winx/winy/winw/winh inside an existing EnsureApplication_<appkey>() kept for append.
* @ingroup
*
* @return     true if the Ensure function was found and updated (or geometry already matched).
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_UpdateEnsureGeometryInExisting(XSTRING& appkey, int winx, int winy, int winw, int winh)
{
  if(appkey.IsEmpty()) return false;
  if((winw <= 0) || (winh <= 0)) return false;

  XSTRING needle;
  needle.Format(NL("function EnsureApplication_%s"), appkey.Get());

  bool found    = false;
  int  depth    = 0;
  bool seenopen = false;

  for(XDWORD c=0; c<scriptrecord_existinglines.GetSize(); c++)
    {
      XSTRING* line = scriptrecord_existinglines.Get(c);
      if(!line) continue;

      if(!found)
        {
          if(line->Find(needle.Get(), false) == XSTRING_NOTFOUND) continue;
          found    = true;
          depth    = 0;
          seenopen = false;
        }

      {
        XSTRING pattern;
        pattern.Format(NL("var %s"), NL("winx"));
        if(line->Find(pattern.Get(), false) != XSTRING_NOTFOUND) line->Format(NL("  var winx        = %d;"), winx);
        pattern.Format(NL("var %s"), NL("winy"));
        if(line->Find(pattern.Get(), false) != XSTRING_NOTFOUND) line->Format(NL("  var winy        = %d;"), winy);
        pattern.Format(NL("var %s"), NL("winw"));
        if(line->Find(pattern.Get(), false) != XSTRING_NOTFOUND) line->Format(NL("  var winw        = %d;"), winw);
        pattern.Format(NL("var %s"), NL("winh"));
        if(line->Find(pattern.Get(), false) != XSTRING_NOTFOUND) line->Format(NL("  var winh        = %d;"), winh);
      }

      for(XDWORD i=0; i<line->GetSize(); i++)
        {
          XCHAR ch = line->Get()[i];
          if(ch == _C('{'))
            {
              depth++;
              seenopen = true;
            }
           else if(ch == _C('}'))
            {
              depth--;
            }
        }

      if(found && seenopen && (depth <= 0)) break;
    }

  if(found)
    {
      ScriptRecord_Print(NL("[Script Rec] Updated EnsureApplication_%s geometry: %d,%d %dx%d"), appkey.Get(), winx, winy, winw, winh);
    }

  return found;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_ParseQuotedAssign(XSTRING* line, XCHAR* varname, XSTRING& outvalue)
* @brief      Parse  var varname = "value";  from a script line
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_ParseQuotedAssign(XSTRING* line, XCHAR* varname, XSTRING& outvalue)
{
  outvalue.Empty();
  if(!line || !varname) return false;

  XSTRING pattern;
  pattern.Format(NL("var %s"), varname);
  int pos = line->Find(pattern.Get(), false);
  if(pos == XSTRING_NOTFOUND) return false;

  int q1 = line->FindCharacter(_C('\"'), (XDWORD)pos);
  if(q1 < 0) return false;
  int q2 = line->FindCharacter(_C('\"'), (XDWORD)(q1 + 1));
  if(q2 < 0 || q2 <= q1 + 1) return false;

  outvalue.Set(line->Get() + q1 + 1, (XDWORD)(q2 - q1 - 1));
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_ParseIntAssign(XSTRING* line, XCHAR* varname, int& outvalue)
* @brief      Parse  var varname = 123;  from a script line
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_ParseIntAssign(XSTRING* line, XCHAR* varname, int& outvalue)
{
  outvalue = 0;
  if(!line || !varname) return false;

  XSTRING pattern;
  pattern.Format(NL("var %s"), varname);
  int pos = line->Find(pattern.Get(), false);
  if(pos == XSTRING_NOTFOUND) return false;

  int eq = line->FindCharacter(_C('='), (XDWORD)pos);
  if(eq < 0) return false;

  outvalue = line->ConvertToInt(eq + 1, NULL, false);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void ACTIONSCRIPTQA::ScriptRecord_MakeAppKey(XSTRING& appname, XSTRING& appkey)
* @brief      Build a JS-safe EnsureApplication_<key> suffix from the exe name
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
void ACTIONSCRIPTQA::ScriptRecord_MakeAppKey(XSTRING& appname, XSTRING& appkey)
{
  appkey.Empty();

  XSTRING probe;
  for(XDWORD c=0; c<appname.GetSize(); c++)
    {
      XCHAR ch = appname.Get()[c];
      if(probe.Character_IsAlpha(ch) || probe.Character_IsNumber(ch, false))
        {
          appkey.Add(ch);
        }
       else if(appkey.GetSize() && appkey.Character_GetLast() != _C('_'))
        {
          appkey.Add(_C('_'));
        }
    }

  while(appkey.GetSize() && appkey.Character_GetLast() == _C('_'))
    {
      appkey.DeleteLastCharacter();
    }

  if(appkey.IsEmpty()) appkey = NL("app");
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_IsBrowserApp(XSTRING& appname, XPATH& apppath)
* @brief      True if the captured process looks like Chrome, Edge or Firefox
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_IsBrowserApp(XSTRING& appname, XPATH& apppath)
{
  XSTRING probe;

  probe = appname.Get();
  probe.ToLowerCase();
  if(probe.Find(NL("chrome"), false)  != XSTRING_NOTFOUND) return true;
  if(probe.Find(NL("msedge"), false)  != XSTRING_NOTFOUND) return true;
  if(probe.Find(NL("firefox"), false) != XSTRING_NOTFOUND) return true;
  if(probe.Compare(NL("edge.exe"), false) == 0) return true;
  if(probe.Compare(NL("edge"), false) == 0) return true;

  probe = apppath.Get();
  probe.ToLowerCase();
  if(probe.Find(NL("chrome"), false)  != XSTRING_NOTFOUND) return true;
  if(probe.Find(NL("msedge"), false)  != XSTRING_NOTFOUND) return true;
  if(probe.Find(NL("firefox"), false) != XSTRING_NOTFOUND) return true;
  if(probe.Find(NL("\\edge\\"), false) != XSTRING_NOTFOUND) return true;
  if(probe.Find(NL("/edge/"), false) != XSTRING_NOTFOUND) return true;

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void ACTIONSCRIPTQA::ScriptRecord_BrowserWindowTitle(...)
* @brief      Stable short title for browsers (page titles change and may contain '%' / crash FormatArg)
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
void ACTIONSCRIPTQA::ScriptRecord_BrowserWindowTitle(XSTRING& appname, XPATH& apppath, XSTRING& windowtitle)
{
  XSTRING probe = appname.Get();
  probe.ToLowerCase();

  if(probe.Find(NL("msedge"), false) != XSTRING_NOTFOUND || probe.Compare(NL("edge.exe"), false) == 0)
    {
      windowtitle = NL("Microsoft Edge");
      return;
    }

  if(probe.Find(NL("firefox"), false) != XSTRING_NOTFOUND)
    {
      windowtitle = NL("Mozilla Firefox");
      return;
    }

  probe = apppath.Get();
  probe.ToLowerCase();
  if(probe.Find(NL("msedge"), false) != XSTRING_NOTFOUND || probe.Find(NL("\\edge\\"), false) != XSTRING_NOTFOUND || probe.Find(NL("/edge/"), false) != XSTRING_NOTFOUND)
    {
      windowtitle = NL("Microsoft Edge");
      return;
    }

  if(probe.Find(NL("firefox"), false) != XSTRING_NOTFOUND)
    {
      windowtitle = NL("Mozilla Firefox");
      return;
    }

  // Default browser family (chrome / chromium).
  windowtitle = NL("Google Chrome");
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void ACTIONSCRIPTQA::ScriptRecord_AddJSVarString(...)
* @brief      Emit  var name = "value";  without XSTRING::Format (avoids FormatArg hangs)
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
void ACTIONSCRIPTQA::ScriptRecord_AddJSVarString(XFILETXT& file, XCHAR* varname, XSTRING& value)
{
  if(!varname) return;

  XSTRING escaped;
  ScriptRecord_EscapeForJS(value, escaped);

  XSTRING line;
  line  = NL("  var ");
  line += varname;
  line += NL("     = \"");
  line += escaped;
  line += NL("\";");
  file.AddLine(line);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_WriteEnsureApplicationForApp(...)
* @brief      Write EnsureApplication_<key>() _ launch once, focus, leave ready for tests
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_WriteEnsureApplicationForApp(XFILETXT& file, XSTRING& appname, XPATH& apppath, XSTRING& windowtitle, XSTRING& appkey, int winx, int winy, int winw, int winh)
{
  XSTRING line;
  XPATH   pathscript = apppath;
  ScriptRecord_PathForScript(pathscript);

  bool isbrowser = ScriptRecord_IsBrowserApp(appname, apppath);
  bool hasgeometry = ((winw > 0) && (winh > 0));

  line.Format(NL("function EnsureApplication_%s()"), appkey.Get());
  file.AddLine(line);
  file.AddLine(NL("{"));
  ScriptRecord_AddJSVarString(file, NL("appname"), appname);
  {
    XSTRING pathstr = pathscript.Get();
    ScriptRecord_AddJSVarString(file, NL("apppath"), pathstr);
  }
  ScriptRecord_AddJSVarString(file, NL("windowtitle"), windowtitle);
  if(isbrowser)
    {
      file.AddLine(NL("  // Browser detected: URL cannot be captured - edit this value before running."));
      file.AddLine(NL("  var url         = \"https://EDIT_ME/\";"));
    }
  line.Format(NL("  var winx        = %d;"), winx);
  file.AddLine(line);
  line.Format(NL("  var winy        = %d;"), winy);
  file.AddLine(line);
  line.Format(NL("  var winw        = %d;"), winw);
  file.AddLine(line);
  line.Format(NL("  var winh        = %d;"), winh);
  file.AddLine(line);
  file.AddLine(NL("  var key         = appname;"));
  file.AddLine(NL(""));
  file.AddLine(NL("  // Already prepared in this script run: restore geometry + focus."));
  file.AddLine(NL("  if(__qa_application_ready[key])"));
  file.AddLine(NL("    {"));
  file.AddLine(NL("      return ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh);"));
  file.AddLine(NL("    }"));
  file.AddLine(NL(""));
  // Short probe only: do not burn __qa_timeout_ms before OpenURL/Exec.
  file.AddLine(NL("  var already = WaitWindow(appname, windowtitle, 2000);"));
  file.AddLine(NL("  if(already)"));
  file.AddLine(NL("    {"));
  file.AddLine(NL("      Console_Printf(\"[Tests] Already running: %s / %s\\n\", appname, windowtitle);"));
  file.AddLine(NL("    }"));
  file.AddLine(NL(""));
  if(isbrowser)
    {
      // Always navigate: a reused Chrome on the wrong page makes the sequence look random.
      file.AddLine(NL("  if(!OpenURL(url))"));
      file.AddLine(NL("    {"));
      file.AddLine(NL("      Console_Printf(\"[Tests] FAIL OpenURL %s\\n\", url);"));
      file.AddLine(NL("      return false;"));
      file.AddLine(NL("    }"));
      file.AddLine(NL(""));
      file.AddLine(NL("  if(!WaitWindow(appname, windowtitle, __qa_timeout_ms))"));
      file.AddLine(NL("    {"));
      file.AddLine(NL("      Console_Printf(\"[Tests] FAIL window not found: %s\\n\", windowtitle);"));
      file.AddLine(NL("      TerminateAplication(appname);"));
      file.AddLine(NL("      return false;"));
      file.AddLine(NL("    }"));
      file.AddLine(NL(""));
      file.AddLine(NL("  Console_Printf(\"[Tests] Opened URL %s\\n\", url);"));
      file.AddLine(NL("  Sleep(800);"));
    }
   else
    {
      file.AddLine(NL("  if(!already)"));
      file.AddLine(NL("    {"));
      file.AddLine(NL("      if(!ExecApplication(apppath))"));
      file.AddLine(NL("        {"));
      file.AddLine(NL("          Console_Printf(\"[Tests] FAIL ExecApplication %s\\n\", apppath);"));
      file.AddLine(NL("          return false;"));
      file.AddLine(NL("        }"));
      file.AddLine(NL(""));
      file.AddLine(NL("      if(!WaitWindow(appname, windowtitle, __qa_timeout_ms))"));
      file.AddLine(NL("        {"));
      file.AddLine(NL("          Console_Printf(\"[Tests] FAIL window not found: %s\\n\", windowtitle);"));
      file.AddLine(NL("          TerminateAplication(appname);"));
      file.AddLine(NL("          return false;"));
      file.AddLine(NL("        }"));
      file.AddLine(NL(""));
      file.AddLine(NL("      Console_Printf(\"[Tests] Started %s\\n\", apppath);"));
      // External apps often finish creating the real HWND after WaitWindow first sees a stub.
      file.AddLine(NL("      Sleep(1200);"));
      file.AddLine(NL("    }"));
    }
  file.AddLine(NL(""));
  file.AddLine(NL("  if(!ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh))"));
  file.AddLine(NL("    {"));
  file.AddLine(NL("      Console_Printf(\"[Tests] FAIL layout/focus for %s / %s\\n\", appname, windowtitle);"));
  file.AddLine(NL("      return false;"));
  file.AddLine(NL("    }"));
  file.AddLine(NL("  __qa_application_ready[key] = true;"));
  file.AddLine(NL("  Console_Printf(\"[Tests] Ready: %s / %s\\n\", appname, windowtitle);"));
  file.AddLine(NL("  return true;"));
  file.AddLine(NL("}"));
  file.AddLine(NL(""));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_WriteCommonHelpers(XFILETXT& file)
* @brief      Write shared WaitWindow / naming / evidence helpers for recorded scripts
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_WriteCommonHelpers(XFILETXT& file)
{
  file.AddLine(NL("var __qa_application_ready = {};"));
  file.AddLine(NL("// Global timeout (ms) for Screen_GetPosXY / WaitWindow / bitmap waits."));
  file.AddLine(NL("var __qa_timeout_ms = 8000;"));
  file.AddLine(NL(""));
  file.AddLine(NL("function WaitWindow(appname, windowtitle, timeoutms)"));
  file.AddLine(NL("{"));
  file.AddLine(NL("  var outx = { value: 0 };"));
  file.AddLine(NL("  var outy = { value: 0 };"));
  file.AddLine(NL("  if(timeoutms === \"\" || timeoutms === null || timeoutms === undefined) timeoutms = __qa_timeout_ms;"));
  file.AddLine(NL("  return (Screen_GetPosXY(appname, windowtitle, outx, outy, timeoutms) == 0);"));
  file.AddLine(NL("}"));
  file.AddLine(NL(""));
  // Retries: console host often wins focus; external apps need a few SetWindowPos pulses.
  file.AddLine(NL("function ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh)"));
  file.AddLine(NL("{"));
  file.AddLine(NL("  var attempt = 0;"));
  file.AddLine(NL("  var okgeo = false;"));
  file.AddLine(NL("  var okfocus = false;"));
  file.AddLine(NL("  var havegeo = ((winw > 0) && (winh > 0));"));
  file.AddLine(NL("  var gotx = { value: 0 };"));
  file.AddLine(NL("  var goty = { value: 0 };"));
  file.AddLine(NL(""));
  file.AddLine(NL("  for(attempt = 1; attempt <= 5; attempt++)"));
  file.AddLine(NL("    {"));
  file.AddLine(NL("      if(havegeo)"));
  file.AddLine(NL("        {"));
  file.AddLine(NL("          // Resize then ALWAYS force outer position (resize paths can leave a stale placement)."));
  file.AddLine(NL("          okgeo = Screen_SetGeometry(appname, windowtitle, winx, winy, winw, winh);"));
  file.AddLine(NL("          if(!okgeo)"));
  file.AddLine(NL("            {"));
  file.AddLine(NL("              okgeo = Screen_Resize(appname, windowtitle, winw, winh);"));
  file.AddLine(NL("            }"));
  file.AddLine(NL("          Screen_SetPosition(appname, windowtitle, winx, winy);"));
  file.AddLine(NL("          Sleep(200);"));
  file.AddLine(NL("          Screen_SetPosition(appname, windowtitle, winx, winy);"));
  file.AddLine(NL("          Sleep(80);"));
  file.AddLine(NL("          if(Screen_GetPosXY(appname, windowtitle, gotx, goty, 800) == 0)"));
  file.AddLine(NL("            {"));
  file.AddLine(NL("              var dx = gotx.value - winx; if(dx < 0) dx = -dx;"));
  file.AddLine(NL("              var dy = goty.value - winy; if(dy < 0) dy = -dy;"));
  file.AddLine(NL("              okgeo = ((dx <= 12) && (dy <= 12));"));
  file.AddLine(NL("              if(!okgeo)"));
  file.AddLine(NL("                {"));
  file.AddLine(NL("                  Screen_SetPosition(appname, windowtitle, winx, winy);"));
  file.AddLine(NL("                  Sleep(120);"));
  file.AddLine(NL("                  if(Screen_GetPosXY(appname, windowtitle, gotx, goty, 500) == 0)"));
  file.AddLine(NL("                    {"));
  file.AddLine(NL("                      dx = gotx.value - winx; if(dx < 0) dx = -dx;"));
  file.AddLine(NL("                      dy = goty.value - winy; if(dy < 0) dy = -dy;"));
  file.AddLine(NL("                      okgeo = ((dx <= 12) && (dy <= 12));"));
  file.AddLine(NL("                    }"));
  file.AddLine(NL("                   else okgeo = false;"));
  file.AddLine(NL("                }"));
  file.AddLine(NL("            }"));
  file.AddLine(NL("           else okgeo = false;"));
  file.AddLine(NL("        }"));
  file.AddLine(NL("       else okgeo = true;"));
  file.AddLine(NL("      okfocus = Screen_SetFocus(appname, windowtitle);"));
  file.AddLine(NL("      Sleep(180);"));
  file.AddLine(NL("      if(okgeo && okfocus) break;"));
  file.AddLine(NL("      Console_Printf(\"[Tests] layout retry %d focus=%s geo=%s (want %d,%d got %d,%d)\\n\", attempt, okfocus ? \"ok\" : \"fail\", okgeo ? \"ok\" : \"fail\", winx, winy, gotx.value, goty.value);"));
  file.AddLine(NL("    }"));
  file.AddLine(NL(""));
  file.AddLine(NL("  if(havegeo) Console_Printf(\"[Tests] Geometry pos %d,%d client %dx%d (got %d,%d)\\n\", winx, winy, winw, winh, gotx.value, goty.value);"));
  file.AddLine(NL("  Console_Printf(\"[Tests] Focus %s\\n\", okfocus ? \"ok\" : \"fail\");"));
  file.AddLine(NL("  return (okgeo && okfocus);"));
  file.AddLine(NL("}"));
  file.AddLine(NL(""));
  file.AddLine(NL("function ScriptBaseName(scriptname)"));
  file.AddLine(NL("{"));
  file.AddLine(NL("  var base = scriptname;"));
  file.AddLine(NL("  var dot  = -1;"));
  file.AddLine(NL("  if(base == \"\" || base == null || base == undefined) base = GetNameScript();"));
  file.AddLine(NL("  dot = base.indexOf(\".\");"));
  file.AddLine(NL("  if(dot >= 0) base = base.substring(0, dot);"));
  file.AddLine(NL("  return base;"));
  file.AddLine(NL("}"));
  file.AddLine(NL(""));
  file.AddLine(NL("function ListTestFileName(scriptname)"));
  file.AddLine(NL("{"));
  file.AddLine(NL("  return ScriptBaseName(scriptname) + \"_ListTest.json\";"));
  file.AddLine(NL("}"));
  file.AddLine(NL(""));
  file.AddLine(NL("function EvidenceFileName(scriptname)"));
  file.AddLine(NL("{"));
  file.AddLine(NL("  return ScriptBaseName(scriptname) + \"_\" + FileCSV_GetShortDateTime() + \".csv\";"));
  file.AddLine(NL("}"));
  file.AddLine(NL(""));
  file.AddLine(NL("function EvidenceStart(scriptname)"));
  file.AddLine(NL("{"));
  file.AddLine(NL("  var root = GetPathScript();"));
  file.AddLine(NL("  if(root == null || root == undefined) root = \"\";"));
  file.AddLine(NL("  if(root.length > 0)"));
  file.AddLine(NL("    {"));
  file.AddLine(NL("      var last = root.charAt(root.length - 1);"));
  file.AddLine(NL("      if(last != \"\\\\\" && last != \"/\") root = root + \"\\\\\";"));
  file.AddLine(NL("    }"));
  file.AddLine(NL("  var dir  = root + \"evidences\";"));
  file.AddLine(NL("  var path = dir + \"\\\\\" + EvidenceFileName(scriptname);"));
  file.AddLine(NL("  MakeDir(dir);"));
  file.AddLine(NL("  if(!FileCSV_Create(path)) return false;"));
  file.AddLine(NL("  if(!FileCSV_SetHeader(\"ID\", \"Description\", \"Result\")) return false;"));
  file.AddLine(NL("  if(!FileCSV_Save()) return false;"));
  file.AddLine(NL("  return true;"));
  file.AddLine(NL("}"));
  file.AddLine(NL(""));
  file.AddLine(NL("function EvidenceAdd(id, description, result)"));
  file.AddLine(NL("{"));
  file.AddLine(NL("  var idstr = \"\";"));
  file.AddLine(NL("  if(id !== \"\" && id !== null && id !== undefined) idstr = \"\" + (id | 0);"));
  file.AddLine(NL("  return FileCSV_AddRecord(idstr, description, result);"));
  file.AddLine(NL("}"));
  file.AddLine(NL(""));
  file.AddLine(NL("function EvidenceEnd()"));
  file.AddLine(NL("{"));
  file.AddLine(NL("  FileCSV_Save();"));
  file.AddLine(NL("  return FileCSV_Close();"));
  file.AddLine(NL("}"));
  file.AddLine(NL(""));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_WriteMain(XFILETXT& file, ACTIONSCRIPTQA_SCRIPTRECORD_SESSION* currentsession)
* @brief      Write main(): EnsureApplication_<app> before each app's tests (once per app)
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_WriteMain(XFILETXT& file, ACTIONSCRIPTQA_SCRIPTRECORD_SESSION* currentsession)
{
  XSTRING line;
  XSTRING lastkey;
  bool    writeensure = ScriptRecord_ShouldWriteEnsureApplication();

  file.AddLine(NL("function main()"));
  file.AddLine(NL("{"));

  for(XDWORD c=0; c<scriptrecord_sessions.GetSize(); c++)
    {
      ACTIONSCRIPTQA_SCRIPTRECORD_SESSION* session = scriptrecord_sessions.Get(c);
      if(!session) continue;

      if(writeensure && !session->appkey.IsEmpty() && session->appkey.Compare(lastkey) != 0)
        {
          line.Format(NL("  if(!EnsureApplication_%s()) return;"), session->appkey.Get());
          file.AddLine(line);
          lastkey = session->appkey.Get();
        }

      line.Format(NL("  %s_%03d();"), session->timed ? NL("Timed") : NL("Recorded"), (int)session->id);
      file.AddLine(line);
    }

  if(currentsession)
    {
      if(writeensure && !currentsession->appkey.IsEmpty() && currentsession->appkey.Compare(lastkey) != 0)
        {
          line.Format(NL("  if(!EnsureApplication_%s()) return;"), currentsession->appkey.Get());
          file.AddLine(line);
        }

      line.Format(NL("  %s_%03d();"), currentsession->timed ? NL("Timed") : NL("Recorded"), (int)currentsession->id);
      file.AddLine(line);
    }

  file.AddLine(NL("}"));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ACTIONSCRIPTQA::ScriptRecord_WriteScript()
* @brief      Write / refresh the recorded .js under scripts/ (append session if file exists)
* @ingroup
*
* --------------------------------------------------------------------------------------------------------------------*/
bool ACTIONSCRIPTQA::ScriptRecord_WriteScript()
{
  XSTRING* outname = APPFLOW_CFG.ScriptRecord_GetOutputScript();
  if(!outname || outname->IsEmpty()) return false;

  ScriptRecord_PrepareRecordedLayout();

  XPATH xpath;
  if(!ScriptRecord_ResolveScriptPath(xpath)) return false;

  XPATH apppathscript = scriptrecord_apppath;
  ScriptRecord_PathForScript(apppathscript);

  XSTRING appkey;
  ScriptRecord_MakeAppKey(scriptrecord_appname, appkey);

  XDWORD sessionid = scriptrecord_timed ? scriptrecord_timedsessionindex : scriptrecord_sessionindex;

  ACTIONSCRIPTQA_SCRIPTRECORD_SESSION currentsession;
  currentsession.id          = sessionid;
  currentsession.timed       = scriptrecord_timed;
  currentsession.appname     = scriptrecord_appname.Get();
  currentsession.apppath     = apppathscript.Get();
  currentsession.windowtitle = scriptrecord_windowtitle.Get();
  currentsession.appkey      = appkey.Get();
  currentsession.winx        = scriptrecord_winx;
  currentsession.winy        = scriptrecord_winy;
  currentsession.winw        = scriptrecord_winw;
  currentsession.winh        = scriptrecord_winh;

  // Write to .tmp then rename so a failed/interrupted WriteAllFile cannot leave a
  // truncated Tests_Recorded.js (Duktape: SyntaxError end of input).
  XPATH xpathtmp;
  xpathtmp = xpath.Get();
  xpathtmp.Add(NL(".tmp"));

  XFILETXT file;
  if(!file.Create(xpathtmp))
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_CANNOT_CREATE), xpathtmp.Get());
      return false;
    }

  XSTRING line;
  bool    needhelpers = true;

  // ensurekeyswritten only dedupes EnsureApplication within THIS WriteScript pass.
  // Clearing each pass is required when appending Recorded_NNN: otherwise a prior
  // pass marks the app as "written" while kept lines no longer contain the function
  // (missing EnsureApplication_* at runtime).
  scriptrecord_ensurekeyswritten.DeleteContents();
  scriptrecord_ensurekeyswritten.DeleteAll();
  if(!scriptrecord_existinglines.GetSize())
    {
      scriptrecord_readymapwritten = false;
    }

  if(scriptrecord_existinglines.GetSize())
    {
      for(XDWORD c=0; c<scriptrecord_existinglines.GetSize(); c++)
        {
          XSTRING* existing = scriptrecord_existinglines.Get(c);
          if(existing) file.AddLine(*existing);
        }

      needhelpers = !ScriptRecord_ExistingHasHelpers();

      // Ensure a blank separator before helpers / new session function.
      XSTRING* last = scriptrecord_existinglines.Get(scriptrecord_existinglines.GetSize()-1);
      if(!last || !last->IsEmpty()) file.AddLine(NL(""));

      if(needhelpers)
        {
          ScriptRecord_WriteCommonHelpers(file);
          scriptrecord_readymapwritten = true;
        }
       else if(!ScriptRecord_ExistingHasReadyMap() && !scriptrecord_readymapwritten)
        {
          file.AddLine(NL("var __qa_application_ready = {};"));
          file.AddLine(NL(""));
          scriptrecord_readymapwritten = true;
        }
    }
   else
    {
      file.AddLine(NL("// ----------------------------------------------------------------------------"));
      line.Format(NL("// Capture script — ActionScriptQA recorder (F1 standard / F2 timed / F3 save)"));
      file.AddLine(line);
      line.Format(NL("// Sequence file: %s  (folder = capture prefix without NNN)"), xpath.Get());
      file.AddLine(line);
      file.AddLine(NL("// Evidence CSV: evidences/<GetNameScript()>_<datetime>.csv"));
      file.AddLine(NL("// Layout: assets/Tests/<prefix>/{graphics,evidences}/ + <prefix>NNN.js"));
      file.AddLine(NL("// F1: Recorded_NNN(). F2: Timed_NNN() with delayms + Sleep. F5 click-zone, F6 wait-zone."));
      if(ScriptRecord_ShouldWriteEnsureApplication())
        {
          file.AddLine(NL("// First script of sequence: EnsureApplication_<app>() launches/positions the app."));
        }
       else
        {
          file.AddLine(NL("// Continuation script: EnsureApplication_* lives in prefix001.js only."));
        }
      file.AddLine(NL("// ----------------------------------------------------------------------------"));
      file.AddLine(NL(""));
      ScriptRecord_WriteCommonHelpers(file);
      scriptrecord_readymapwritten = true;
    }

  // EnsureApplication_<key> only in sequence 001 (first capture script of the series).
  if(ScriptRecord_ShouldWriteEnsureApplication())
    {
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_WRITESCRIPT_ENSURING_APPLICATION_HE));
      for(XDWORD c=0; c<scriptrecord_sessions.GetSize(); c++)
        {
          ACTIONSCRIPTQA_SCRIPTRECORD_SESSION* session = scriptrecord_sessions.Get(c);
          if(!session || session->appkey.IsEmpty()) continue;
          if(ScriptRecord_ExistingHasEnsureAppKey(session->appkey)) continue;

          if(ScriptRecord_IsBrowserApp(session->appname, session->apppath))
            {
              ScriptRecord_BrowserWindowTitle(session->appname, session->apppath, session->windowtitle);
            }

          ScriptRecord_WriteEnsureApplicationForApp(file, session->appname, session->apppath, session->windowtitle, session->appkey, session->winx, session->winy, session->winw, session->winh);

          XSTRING* keycopy = GEN_NEW XSTRING();
          if(keycopy)
            {
              (*keycopy) = session->appkey.Get();
              scriptrecord_ensurekeyswritten.Add(keycopy);
            }
        }

      if(!appkey.IsEmpty() && !ScriptRecord_ExistingHasEnsureAppKey(appkey))
        {
          ScriptRecord_WriteEnsureApplicationForApp(file, scriptrecord_appname, apppathscript, scriptrecord_windowtitle, appkey, scriptrecord_winx, scriptrecord_winy, scriptrecord_winw, scriptrecord_winh);

          XSTRING* keycopy = GEN_NEW XSTRING();
          if(keycopy)
            {
              (*keycopy) = appkey.Get();
              scriptrecord_ensurekeyswritten.Add(keycopy);
            }
        }
    }

  ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_WRITESCRIPT_WRITING_RECORDED_STEPS), (int)sessionid, (int)scriptrecord_steps.GetSize());
  line.Format(NL("function %s_%03d()"), scriptrecord_timed ? NL("Timed") : NL("Recorded"), (int)sessionid);
  file.AddLine(line);
  file.AddLine(NL("{"));

  file.AddLine(NL("  var scriptname  = GetNameScript();"));
  line.Format(NL("  var session     = \"%s_%03d\";"), scriptrecord_timed ? NL("Timed") : NL("Recorded"), (int)sessionid);
  file.AddLine(line);
  ScriptRecord_AddJSVarString(file, NL("appname"), scriptrecord_appname);
  {
    XSTRING pathstr = apppathscript.Get();
    ScriptRecord_AddJSVarString(file, NL("apppath"), pathstr);
  }
  ScriptRecord_AddJSVarString(file, NL("windowtitle"), scriptrecord_windowtitle);
  line.Format(NL("  var winx        = %d;"), scriptrecord_winx);
  file.AddLine(line);
  line.Format(NL("  var winy        = %d;"), scriptrecord_winy);
  file.AddLine(line);
  line.Format(NL("  var winw        = %d;"), scriptrecord_winw);
  file.AddLine(line);
  line.Format(NL("  var winh        = %d;"), scriptrecord_winh);
  file.AddLine(line);

  file.AddLine(NL("  var outx = { value: 0 };"));
  file.AddLine(NL("  var outy = { value: 0 };"));
  file.AddLine(NL("  var i = 0;"));
  file.AddLine(NL("  var status = 1;"));
  file.AddLine(NL("  var stepresult = \"PASS\";"));
  file.AddLine(NL("  var stepdesc = \"\";"));
  file.AddLine(NL("  var catalogpath = \"\";"));
  file.AddLine(NL("  var listloaded = false;"));
  file.AddLine(NL(""));
  file.AddLine(NL("  Console_Printf(\"[Tests] Start %s / %s\\n\", scriptname, session);"));
  file.AddLine(NL(""));
  // Evidence is optional: never abort input playback if CSV creation fails.
  file.AddLine(NL("  var evidenceok = EvidenceStart(scriptname);"));
  file.AddLine(NL("  if(!evidenceok)"));
  file.AddLine(NL("    {"));
  file.AddLine(NL("      Console_Printf(\"[Tests] WARN EvidenceStart/FileCSV — continuing without CSV\\n\");"));
  file.AddLine(NL("    }"));
  file.AddLine(NL("   else"));
  file.AddLine(NL("    {"));
  file.AddLine(NL("      Console_Printf(\"[Tests] Evidence CSV %s\\n\", FileCSV_GetPath());"));
  file.AddLine(NL("    }"));
  file.AddLine(NL(""));
  file.AddLine(NL("  catalogpath = GetPathScript() + ListTestFileName(scriptname);"));
  file.AddLine(NL("  if(IsItExists(catalogpath))"));
  file.AddLine(NL("    {"));
  file.AddLine(NL("      if(TraceTests_Load(catalogpath))"));
  file.AddLine(NL("        {"));
  file.AddLine(NL("          listloaded = true;"));
  file.AddLine(NL("          if(evidenceok) EvidenceAdd(\"\", \"TraceTests_Load\", \"PASS\");"));
  file.AddLine(NL("          Console_Printf(\"[Tests] ListTest loaded %s\\n\", catalogpath);"));
  file.AddLine(NL("        }"));
  file.AddLine(NL("       else"));
  file.AddLine(NL("        {"));
  file.AddLine(NL("          if(evidenceok) EvidenceAdd(\"\", \"TraceTests_Load\", \"FAIL\");"));
  file.AddLine(NL("          Console_Printf(\"[Tests] FAIL TraceTests_Load %s\\n\", catalogpath);"));
  file.AddLine(NL("        }"));
  file.AddLine(NL("    }"));
  file.AddLine(NL("   else"));
  file.AddLine(NL("    {"));
  file.AddLine(NL("      if(evidenceok) EvidenceAdd(\"\", \"TraceTests_Load\", \"SKIP\");"));
  file.AddLine(NL("      Console_Printf(\"[Tests] ListTest not found (optional) %s\\n\", catalogpath);"));
  file.AddLine(NL("    }"));
  file.AddLine(NL(""));
  file.AddLine(NL("  // Application is started/focused from main() via EnsureApplication_<app>() before this test."));
  file.AddLine(NL("  if(!ApplyWindowLayout(appname, windowtitle, winx, winy, winw, winh))"));
  file.AddLine(NL("    {"));
  file.AddLine(NL("      Console_Printf(\"[Tests] FAIL layout/focus before %s\\n\", session);"));
  file.AddLine(NL("      if(listloaded) TraceTests_DeleteAll();"));
  file.AddLine(NL("      if(evidenceok) EvidenceEnd();"));
  file.AddLine(NL("      return;"));
  file.AddLine(NL("    }"));
  file.AddLine(NL("  // Tighter match reduces false positives on small placeholder / icon crops."));
  file.AddLine(NL("  Screen_SetBmpFindCFG(8, 25);"));
  // Timed: no extra settle Sleep here — first action delayms is the gap from SelectApp/ready.
  if(!scriptrecord_timed)
    {
      file.AddLine(NL("  Sleep(300);"));
    }
  file.AddLine(NL(""));

  file.AddLine(NL("  var actions = ["));
  for(XDWORD c=0; c<scriptrecord_steps.GetSize(); c++)
    {
      ACTIONSCRIPTQA_SCRIPTRECORD_STEP* step = scriptrecord_steps.Get(c);
      if(!step) continue;

      XSTRING escaped;
      XCHAR*  comma = (c + 1 < scriptrecord_steps.GetSize()) ? NL(",") : NL("");

      switch(step->type)
        {
          case ACTIONSCRIPTQA_SCRIPTRECORD_STEP_TEXT :
                ScriptRecord_EscapeForJS(step->text, escaped);
                line.Format(NL("    { type: \"text\", value: \"%s\", delayms: %d }%s"),
                            escaped.Get(), (int)step->delayms, comma);
                break;

          case ACTIONSCRIPTQA_SCRIPTRECORD_STEP_KEY :
                ScriptRecord_EscapeForJS(step->text, escaped);
                line.Format(NL("    { type: \"key\", value: \"%s\", delayms: %d }%s"),
                            escaped.Get(), (int)step->delayms, comma);
                break;

          case ACTIONSCRIPTQA_SCRIPTRECORD_STEP_KEYDOWN :
                ScriptRecord_EscapeForJS(step->text, escaped);
                line.Format(NL("    { type: \"keydown\", value: \"%s\", delayms: %d }%s"),
                            escaped.Get(), (int)step->delayms, comma);
                break;

          case ACTIONSCRIPTQA_SCRIPTRECORD_STEP_KEYUP :
                ScriptRecord_EscapeForJS(step->text, escaped);
                line.Format(NL("    { type: \"keyup\", value: \"%s\", delayms: %d }%s"),
                            escaped.Get(), (int)step->delayms, comma);
                break;

          case ACTIONSCRIPTQA_SCRIPTRECORD_STEP_WAIT :
                line.Format(NL("    { type: \"wait\", bmp: \"%s\", timeoutms: %d, intervalms: %d, delayms: %d }%s"),
                            step->bitmapname.Get(),
                            APPFLOW_CFG.ScriptRecord_GetWaitTimeoutMs(),
                            APPFLOW_CFG.ScriptRecord_GetWaitIntervalMs(),
                            (int)step->delayms,
                            comma);
                break;

          case ACTIONSCRIPTQA_SCRIPTRECORD_STEP_MOVE :
                line.Format(NL("    { type: \"move\", x: %d, y: %d, delayms: %d }%s"),
                            step->layoutx, step->layouty, (int)step->delayms, comma);
                break;

          case ACTIONSCRIPTQA_SCRIPTRECORD_STEP_CLICK :
          default :
                line.Format(NL("    { type: \"click\", bmp: \"%s\", x: %d, y: %d, delayms: %d }%s"),
                            step->bitmapname.Get(), step->layoutx, step->layouty, (int)step->delayms, comma);
                break;
        }

      file.AddLine(line);
    }
  file.AddLine(NL("  ];"));
  file.AddLine(NL(""));
  // Timed: schedule against a monotonic XTIMER origin so per-step overhead never accumulates.
  // Defer CSV disk flushes until EvidenceEnd(). Re-focus before keydown/click/text (not keyup)
  // so SendInput hits the target after F8 console Minimize / long waits steal foreground.
  if(scriptrecord_timed)
    {
      file.AddLine(NL("  if(evidenceok) FileCSV_SetAutoFlush(false);"));
      file.AddLine(NL("  Timer_Reset();"));
      file.AddLine(NL("  var targetms = 0;"));
      file.AddLine(NL(""));
    }
  file.AddLine(NL("  for(i = 0; i < actions.length; i++)"));
  file.AddLine(NL("    {"));
  if(scriptrecord_timed)
    {
      file.AddLine(NL("      var waitms = actions[i].delayms;"));
      file.AddLine(NL("      if(waitms == null || waitms == undefined) waitms = 0;"));
      file.AddLine(NL("      targetms += waitms;"));
      // Absolute schedule catches up after SetFocus/IO overhead — but collapsing a
      // keyup onto its keydown (hold=0) makes GetAsyncKeyState miss the press (KQ
      // title "Press any key" / AGI toggles). Keep at least waitms of real hold.
      file.AddLine(NL("      if(actions[i].type == \"keyup\")"));
      file.AddLine(NL("        {"));
      file.AddLine(NL("          var nowms = Timer_GetMilliSeconds();"));
      file.AddLine(NL("          if(targetms < (nowms + waitms)) targetms = nowms + waitms;"));
      file.AddLine(NL("        }"));
      file.AddLine(NL("      Timer_WaitUntil(targetms);"));
      file.AddLine(NL("      if((actions[i].type != \"keyup\") && (actions[i].type != \"wait\"))"));
      file.AddLine(NL("        {"));
      file.AddLine(NL("          Screen_SetFocus(appname, windowtitle);"));
      file.AddLine(NL("        }"));
    }
   else
    {
      file.AddLine(NL("      Sleep(120);"));
      file.AddLine(NL("      Screen_SetFocus(appname, windowtitle);"));
    }
  file.AddLine(NL("      stepresult = \"PASS\";"));
  file.AddLine(NL("      stepdesc = actions[i].type;"));
  file.AddLine(NL(""));
  file.AddLine(NL("      if(actions[i].type == \"move\")"));
  file.AddLine(NL("        {"));
  file.AddLine(NL("          stepdesc = \"move\";"));
  file.AddLine(NL("          var layoutwinx = { value: 0 };"));
  file.AddLine(NL("          var layoutwiny = { value: 0 };"));
  file.AddLine(NL("          if(Screen_GetPosXY(appname, windowtitle, layoutwinx, layoutwiny, __qa_timeout_ms) == 0)"));
  file.AddLine(NL("            {"));
  file.AddLine(NL("              InpSim_Mouse_SetPos(layoutwinx.value + actions[i].x, layoutwiny.value + actions[i].y);"));
  file.AddLine(NL("              Console_Printf(\"[Tests] Move to %d,%d\\n\", layoutwinx.value + actions[i].x, layoutwiny.value + actions[i].y);"));
  file.AddLine(NL("            }"));
  file.AddLine(NL("           else"));
  file.AddLine(NL("            {"));
  file.AddLine(NL("              stepresult = \"FAIL\";"));
  file.AddLine(NL("              Console_Printf(\"[Tests] FAIL move (window pos)\\n\");"));
  file.AddLine(NL("            }"));
  file.AddLine(NL("        }"));
  file.AddLine(NL("      else if(actions[i].type == \"click\")"));
  file.AddLine(NL("        {"));
  file.AddLine(NL("          var foundby = \"bmp\";"));
  file.AddLine(NL("          outx = { value: 0 };"));
  file.AddLine(NL("          outy = { value: 0 };"));
  file.AddLine(NL("          stepdesc = \"click \" + actions[i].bmp;"));
  file.AddLine(NL("          status = Screen_GetPosXY(appname, windowtitle, actions[i].bmp, outx, outy, __qa_timeout_ms);"));
  file.AddLine(NL("          var layoutwinx = { value: 0 };"));
  file.AddLine(NL("          var layoutwiny = { value: 0 };"));
  file.AddLine(NL("          var havewin = (Screen_GetPosXY(appname, windowtitle, layoutwinx, layoutwiny, __qa_timeout_ms) == 0);"));
  file.AddLine(NL("          // Reject false-positive bitmap hits far from the recorded layout anchor."));
  file.AddLine(NL("          if((status == 0) && havewin)"));
  file.AddLine(NL("            {"));
  file.AddLine(NL("              var expx = layoutwinx.value + actions[i].x;"));
  file.AddLine(NL("              var expy = layoutwiny.value + actions[i].y;"));
  file.AddLine(NL("              var dx = outx.value - expx;"));
  file.AddLine(NL("              var dy = outy.value - expy;"));
  file.AddLine(NL("              if(dx < 0) dx = -dx;"));
  file.AddLine(NL("              if(dy < 0) dy = -dy;"));
  file.AddLine(NL("              if((dx > 120) || (dy > 120))"));
  file.AddLine(NL("                {"));
  file.AddLine(NL("                  Console_Printf(\"[Tests] WARN %s bmp hit far from layout (dx=%d dy=%d at %d,%d) - using layout %d,%d\\n\","));
  file.AddLine(NL("                                actions[i].bmp, dx, dy, outx.value, outy.value, expx, expy);"));
  file.AddLine(NL("                  outx.value = expx;"));
  file.AddLine(NL("                  outy.value = expy;"));
  file.AddLine(NL("                  foundby = \"layout-sanity\";"));
  file.AddLine(NL("                }"));
  file.AddLine(NL("            }"));
  file.AddLine(NL("          if(status != 0)"));
  file.AddLine(NL("            {"));
  file.AddLine(NL("              if(havewin)"));
  file.AddLine(NL("                {"));
  file.AddLine(NL("                  outx.value = layoutwinx.value + actions[i].x;"));
  file.AddLine(NL("                  outy.value = layoutwiny.value + actions[i].y;"));
  file.AddLine(NL("                  status = 0;"));
  file.AddLine(NL("                  foundby = \"layout\";"));
  file.AddLine(NL("                  Console_Printf(\"[Tests] WARN %s not found - layout fallback %d,%d\\n\", actions[i].bmp, outx.value, outy.value);"));
  file.AddLine(NL("                }"));
  file.AddLine(NL("            }"));
  file.AddLine(NL("          if(status == 0)"));
  file.AddLine(NL("            {"));
  file.AddLine(NL("              Screen_SetFocus(appname, windowtitle);"));
  if(scriptrecord_timed)
    {
      file.AddLine(NL("              Sleep(16);"));
      file.AddLine(NL("              InpSim_Mouse_Click(outx.value, outy.value);"));
      file.AddLine(NL("              Console_Printf(\"[Tests] Click %s at %d,%d (%s)\\n\", actions[i].bmp, outx.value, outy.value, foundby);"));
    }
   else
    {
      file.AddLine(NL("              Sleep(80);"));
      file.AddLine(NL("              InpSim_Mouse_Click(outx.value, outy.value);"));
      file.AddLine(NL("              Console_Printf(\"[Tests] Click %s at %d,%d (%s)\\n\", actions[i].bmp, outx.value, outy.value, foundby);"));
      file.AddLine(NL("              Sleep(600);"));
    }
  file.AddLine(NL("            }"));
  file.AddLine(NL("           else"));
  file.AddLine(NL("            {"));
  file.AddLine(NL("              stepresult = \"FAIL\";"));
  file.AddLine(NL("              Console_Printf(\"[Tests] FAIL find %s\\n\", actions[i].bmp);"));
  file.AddLine(NL("              if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);"));
  file.AddLine(NL("              if(listloaded) TraceTests_DeleteAll();"));
  file.AddLine(NL("              if(evidenceok) EvidenceEnd();"));
  file.AddLine(NL("              Console_Printf(\"[Tests] FAIL %s / %s (Screen_GetPosXY)\\n\", scriptname, session);"));
  file.AddLine(NL("              return;"));
  file.AddLine(NL("            }"));
  file.AddLine(NL("        }"));
  file.AddLine(NL("      else if(actions[i].type == \"wait\")"));
  file.AddLine(NL("        {"));
  file.AddLine(NL("          stepdesc = \"wait \" + actions[i].bmp;"));
  file.AddLine(NL("          if(Screen_WaitBitmap(appname, windowtitle, actions[i].bmp, __qa_timeout_ms, actions[i].intervalms))"));
  file.AddLine(NL("            {"));
  file.AddLine(NL("              Console_Printf(\"[Tests] PASS wait %s\\n\", actions[i].bmp);"));
  file.AddLine(NL("            }"));
  file.AddLine(NL("           else"));
  file.AddLine(NL("            {"));
  file.AddLine(NL("              stepresult = \"FAIL\";"));
  file.AddLine(NL("              Console_Printf(\"[Tests] FAIL wait %s (timeout)\\n\", actions[i].bmp);"));
  file.AddLine(NL("              if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);"));
  file.AddLine(NL("              if(listloaded) TraceTests_DeleteAll();"));
  file.AddLine(NL("              if(evidenceok) EvidenceEnd();"));
  file.AddLine(NL("              Console_Printf(\"[Tests] FAIL %s / %s (Screen_WaitBitmap)\\n\", scriptname, session);"));
  file.AddLine(NL("              return;"));
  file.AddLine(NL("            }"));
  file.AddLine(NL("        }"));
  file.AddLine(NL("      else if(actions[i].type == \"text\")"));
  file.AddLine(NL("        {"));
  file.AddLine(NL("          stepdesc = \"text\";"));
  if(scriptrecord_timed)
    {
      // Short tap timing for typed chars; delayms already slept before this step.
      file.AddLine(NL("          InpSim_Key_ClickByText(actions[i].value, 30);"));
      file.AddLine(NL("          Console_Printf(\"[Tests] Type text (%d chars)\\n\", actions[i].value.length);"));
    }
   else
    {
      file.AddLine(NL("          Sleep(150);"));
      file.AddLine(NL("          InpSim_Key_ClickByText(actions[i].value, 40);"));
      file.AddLine(NL("          Console_Printf(\"[Tests] Type text (%d chars)\\n\", actions[i].value.length);"));
      file.AddLine(NL("          Sleep(250);"));
    }
  file.AddLine(NL("        }"));
  file.AddLine(NL("      else if(actions[i].type == \"keydown\")"));
  file.AddLine(NL("        {"));
  file.AddLine(NL("          stepdesc = \"keydown \" + actions[i].value;"));
  file.AddLine(NL("          InpSim_Key_PressByLiteral(actions[i].value);"));
  if(scriptrecord_timed)
    {
      file.AddLine(NL("          var realms = Timer_GetMilliSeconds();"));
      file.AddLine(NL("          Console_Printf(\"[Tests] KeyDown %s (want=%d real=%d diff=%d)\\n\", actions[i].value, targetms, realms, realms - targetms);"));
    }
   else
    {
      file.AddLine(NL("          Console_Printf(\"[Tests] KeyDown %s\\n\", actions[i].value);"));
    }
  file.AddLine(NL("        }"));
  file.AddLine(NL("      else if(actions[i].type == \"keyup\")"));
  file.AddLine(NL("        {"));
  file.AddLine(NL("          stepdesc = \"keyup \" + actions[i].value;"));
  file.AddLine(NL("          InpSim_Key_UnPressByLiteral(actions[i].value);"));
  if(scriptrecord_timed)
    {
      file.AddLine(NL("          var realms = Timer_GetMilliSeconds();"));
      file.AddLine(NL("          Console_Printf(\"[Tests] KeyUp %s (want=%d real=%d diff=%d)\\n\", actions[i].value, targetms, realms, realms - targetms);"));
    }
   else
    {
      file.AddLine(NL("          Console_Printf(\"[Tests] KeyUp %s\\n\", actions[i].value);"));
    }
  file.AddLine(NL("        }"));
  file.AddLine(NL("      else if(actions[i].type == \"key\")"));
  file.AddLine(NL("        {"));
  file.AddLine(NL("          stepdesc = \"key \" + actions[i].value;"));
  if(scriptrecord_timed)
    {
      file.AddLine(NL("          InpSim_Key_ClickByLiteral(actions[i].value, 30);"));
      file.AddLine(NL("          Console_Printf(\"[Tests] Key %s\\n\", actions[i].value);"));
    }
   else
    {
      file.AddLine(NL("          Sleep(100);"));
      file.AddLine(NL("          InpSim_Key_ClickByLiteral(actions[i].value, 40);"));
      file.AddLine(NL("          Console_Printf(\"[Tests] Key %s\\n\", actions[i].value);"));
      file.AddLine(NL("          Sleep(200);"));
    }
  file.AddLine(NL("        }"));
  file.AddLine(NL(""));
  file.AddLine(NL("      if(evidenceok) EvidenceAdd(i + 1, stepdesc, stepresult);"));
  file.AddLine(NL("    }"));
  file.AddLine(NL(""));
  file.AddLine(NL("  if(listloaded) TraceTests_DeleteAll();"));
  file.AddLine(NL("  if(evidenceok) EvidenceEnd();"));
  file.AddLine(NL("  Console_Printf(\"[Tests] End %s / %s\\n\", scriptname, session);"));
  file.AddLine(NL("}"));
  file.AddLine(NL(""));

  ScriptRecord_WriteMain(file, &currentsession);

  ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_WRITESCRIPT_FLUSHING_FILE_TO_DISK));
  if(!file.WriteAllFile())
    {
      file.Close();
      ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_WRITEALLFILE_FAILED_FOR), xpathtmp.Get());
      return false;
    }

  file.Close();

  {
    XFILE* xfile = GEN_XFACTORY.Create_File();
    if(!xfile)
      {
        ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_WRITEALLFILE_FAILED_FOR), xpath.Get());
        return false;
      }

    if(xfile->Exist(xpath))
      {
        xfile->Erase(xpath);
      }

    bool renamed = xfile->Rename(xpathtmp, xpath);
    GEN_XFACTORY.Delete_File(xfile);

    if(!renamed)
      {
        ScriptRecord_Print(NL("[Script Rec] ERROR: cannot replace %s with temp write"), xpath.Get());
        return false;
      }
  }

  // Drop cached copies of this path (and any slash-variant ID mismatch) after rewrite.
  #ifdef SCRIPT_CACHE_ACTIVE
  {
    XPATH cachepath = xpath;
    cachepath.Slash_Normalize(false);
    GEN_SCRIPT_CACHE.Cache_Del(GEN_SCRIPT_CACHE.GenerateID(cachepath));
    cachepath = xpath;
    cachepath.Slash_Normalize(true);
    GEN_SCRIPT_CACHE.Cache_Del(GEN_SCRIPT_CACHE.GenerateID(cachepath));
  }
  #endif

  ScriptRecord_Print(TL(ACTIONSCRIPTQA_TRANSLATEID_ACTIONSCRIPTQA_SCRIPTRECORD_WRITESCRIPT_DONE));
  return true;
}

#pragma endregion
