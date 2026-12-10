/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       ActionScriptQA.h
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/
#pragma region INCLUDES

#include "XDateTime.h"
#include "XFSMachine.h"
#include "XObserver.h"
#include "XString.h"
#include "XPath.h"
#include "XScheduler.h"
#include "XVector.h"

#include "DIOStream.h"
#include "DIOURL.h"

#include "Script_XEvent.h"

#include "INPButton.h"

#include "APPFlowConsole.h"

class XFILETXT;

#pragma endregion


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/
#pragma region DEFINES_ENUMS

enum ACTIONSCRIPTQAXFSMEVENTS
{
  ACTIONSCRIPTQA_XFSMEVENT_NONE                = 0 ,
  ACTIONSCRIPTQA_XFSMEVENT_INI                     ,
  ACTIONSCRIPTQA_XFSMEVENT_UPDATE                  ,
  ACTIONSCRIPTQA_XFSMEVENT_END                     ,

  ACTIONSCRIPTQA_LASTEVENT
};


enum ACTIONSCRIPTQAXFSMSTATES
{
  ACTIONSCRIPTQA_XFSMSTATE_NONE                = 0 ,
  ACTIONSCRIPTQA_XFSMSTATE_INI                     ,
  ACTIONSCRIPTQA_XFSMSTATE_UPDATE                  ,
  ACTIONSCRIPTQA_XFSMSTATE_END                     ,

  ACTIONSCRIPTQA_LASTSTATE
};


enum ACTIONSCRIPTQATASKID
{
  ACTIONSCRIPTQATASKID_UNKNOWN                 = 0 ,
  ACTIONSCRIPTQATASKID_CHECKMEMORYSTATUS           ,
};


#define APPLICATION_VERSION                       0
#define APPLICATION_SUBVERSION                    5
#define APPLICATION_SUBVERSIONERR                 0

#define APPLICATION_NAMEAPP                       NL("ActionScriptQA")
#define APPLICATION_NAMEFILE                      NL("actionscriptqa")

#define APPLICATION_OWNER                         NL("EndoraSoft")

#define APPLICATION_YEAROFCREATION                2023

#pragma endregion


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/
#pragma region CLASS

class XTIME;
class XTIMER;
class XRAND;
class XTHREAD;
class XDIR;
class XSCHEDULER;
class XSCHEDULER_XEVENT;
class DIOCHECKTCPIPCONNECTIONS;
class DIOCHECKINTERNETCONNECTION;
class DIOSCRAPERWEBPUBLICIP;
class DIOSCRAPERWEBGEOLOCATIONIP;
class DIOSCRAPERWEBUSERAGENTID;
class GRPBITMAPSECUENCE;
class GRPXEVENT;
class ACTIONSCRIPTQA_CFG;
class SCRIPT;

enum ACTIONSCRIPTQA_SCRIPTRECORD_STEPTYPE
{
  ACTIONSCRIPTQA_SCRIPTRECORD_STEP_CLICK = 0 ,
  ACTIONSCRIPTQA_SCRIPTRECORD_STEP_WAIT      ,
  ACTIONSCRIPTQA_SCRIPTRECORD_STEP_TEXT      ,
  ACTIONSCRIPTQA_SCRIPTRECORD_STEP_KEY       ,  // F1: tap (press+release). F2 legacy.
  ACTIONSCRIPTQA_SCRIPTRECORD_STEP_KEYDOWN   ,  // F2 timed: key down (hold until KEYUP)
  ACTIONSCRIPTQA_SCRIPTRECORD_STEP_KEYUP     ,  // F2 timed: key up
  ACTIONSCRIPTQA_SCRIPTRECORD_STEP_MOVE      ,  // timed: mouse move (layout coords)
};


class ACTIONSCRIPTQA_SCRIPTRECORD_STEP
{
  public:
                                    ACTIONSCRIPTQA_SCRIPTRECORD_STEP  ();
                                   ~ACTIONSCRIPTQA_SCRIPTRECORD_STEP  ();

    ACTIONSCRIPTQA_SCRIPTRECORD_STEPTYPE type;
    XSTRING                         bitmapname;
    XSTRING                         text;          // typed text or key literal (ENTER, TAB, ...)
    int                             layoutx;
    int                             layouty;
    XDWORD                          delayms;       // wall-clock wait before this step (F4 timed)
};


class ACTIONSCRIPTQA_SCRIPTRECORD_SESSION
{
  public:
                                    ACTIONSCRIPTQA_SCRIPTRECORD_SESSION ();
                                   ~ACTIONSCRIPTQA_SCRIPTRECORD_SESSION ();

    XDWORD                          id;
    bool                            timed;         // Timed_NNN vs Recorded_NNN
    XSTRING                         appname;
    XPATH                           apppath;
    XSTRING                         windowtitle;
    XSTRING                         appkey;        // EnsureApplication_<appkey>
    int                             winx;          // outer window geometry at SelectApp
    int                             winy;
    int                             winw;
    int                             winh;
};

class ACTIONSCRIPTQA : public APPFLOWCONSOLE, public XOBSERVER, public XFSMACHINE
{
  public:
                                    ACTIONSCRIPTQA                      ();
    virtual                        ~ACTIONSCRIPTQA                      ();

    bool                            InitFSMachine                       ();

    bool                            AppProc_Ini                         ();
    bool                            AppProc_FirstUpdate                 ();
    bool                            AppProc_Update                      ();
    bool                            AppProc_End                         ();

    bool                            KeyValidSecuences                   (int key);    

    bool                            ExecScripts                         ();
    
    bool                            Show_ActionScriptQAStatus           ();
    bool                            Show_AllStatus                      ();

  private:

    static void                     AdjustLibraries                     (SCRIPT* script);

    void                            HandleEvent_Script                  (SCRIPT_XEVENT* event);
    virtual void                    HandleEvent                         (XEVENT* xevent);

    bool                            Test_GetBaseName                    (XSTRING& scriptentry, XSTRING& basename);
    bool                            Test_GetRootPath                    (XSTRING& basename, XPATH& testroot);
    bool                            Test_EnsureLayout                   (XSTRING& basename);
    bool                            Test_BindGraphics                   (XSTRING& basename);
    bool                            Test_RestoreDefaultGraphics         ();
    bool                            Test_LoadAndRun                     (XSTRING& scriptentry);

    bool                            ScriptRecord_IsActive               ();
    bool                            ScriptRecord_StartOrNewSession      (bool timed);   // F1 / F2
    bool                            ScriptRecord_FinishSave             ();             // F3 / ESC
    bool                            ScriptRecord_FinishDiscard          ();             // F4
    bool                            ScriptRecord_ExecCaptureSequence    ();             // F8
    bool                            ScriptRecord_ReleaseAfterRecord     ();
    bool                            ScriptRecord_EnsureInputDevices     ();
    bool                            ScriptRecord_Update                 ();
    bool                            ScriptRecord_UpdateKeys             (bool holdsonly = false);
    bool                            ScriptRecord_AnyKeyEdgeHeld         ();
    bool                            ScriptRecord_IsTargetInteractionActive(int cursorx, int cursory, bool havecursor);
    bool                            ScriptRecord_SelectApp              (int screenx, int screeny);
    bool                            ScriptRecord_RefreshCapturedGeometry();
    bool                            ScriptRecord_ParkCursorBottomRight  (int& outx, int& outy);
    bool                            ScriptRecord_HotkeyCapture          (ACTIONSCRIPTQA_SCRIPTRECORD_STEPTYPE steptype);
    bool                            ScriptRecord_VerifyAndAct           (ACTIONSCRIPTQA_SCRIPTRECORD_STEPTYPE steptype, XSTRING& bmpname, int layoutx, int layouty, int anchordesktopx, int anchordesktopy);
    bool                            ScriptRecord_CaptureClick           (int screenx, int screeny, ACTIONSCRIPTQA_SCRIPTRECORD_STEPTYPE steptype);
    bool                            ScriptRecord_FlushText              (bool writescript = true);
    bool                            ScriptRecord_AddKeyLiteral          (XCHAR* literal); // F1 tap
    bool                            ScriptRecord_AddKeyEdge             (XCHAR* literal, bool keydown, int buttonid = -1); // F2 press/release
    bool                            ScriptRecord_AddMove                (int screenx, int screeny);
    XDWORD                          ScriptRecord_TakeDelayMs            ();
    XQWORD                          ScriptRecord_NowMs                  ();
    bool                            ScriptRecord_WriteScript            ();
    bool                            ScriptRecord_WriteCommonHelpers     (XFILETXT& file);
    bool                            ScriptRecord_WriteEnsureApplicationForApp(XFILETXT& file, XSTRING& appname, XPATH& apppath, XSTRING& windowtitle, XSTRING& appkey, int winx, int winy, int winw, int winh);
    bool                            ScriptRecord_WriteMain              (XFILETXT& file, ACTIONSCRIPTQA_SCRIPTRECORD_SESSION* currentsession);
    bool                            ScriptRecord_ExistingHasHelpers     ();
    bool                            ScriptRecord_ExistingHasEnsureAppKey(XSTRING& appkey);
    bool                            ScriptRecord_UpdateEnsureGeometryInExisting(XSTRING& appkey, int winx, int winy, int winw, int winh);
    bool                            ScriptRecord_ExistingHasReadyMap    ();
    bool                            ScriptRecord_ParseQuotedAssign      (XSTRING* line, XCHAR* varname, XSTRING& outvalue);
    bool                            ScriptRecord_ParseIntAssign         (XSTRING* line, XCHAR* varname, int& outvalue);
    void                            ScriptRecord_MakeAppKey             (XSTRING& appname, XSTRING& appkey);
    bool                            ScriptRecord_IsBrowserApp           (XSTRING& appname, XPATH& apppath);
    void                            ScriptRecord_BrowserWindowTitle     (XSTRING& appname, XPATH& apppath, XSTRING& windowtitle);
    void                            ScriptRecord_AddJSVarString         (XFILETXT& file, XCHAR* varname, XSTRING& value);
    bool                            ScriptRecord_GetRecordedBaseName    (XSTRING& basename);
    bool                            ScriptRecord_FormatSequencedName    (XSTRING& outname, XDWORD sequence);
    bool                            ScriptRecord_ResolveScriptPath      (XPATH& xpath);
    bool                            ScriptRecord_FindNextFileSequence   (XDWORD& outsequence);
    bool                            ScriptRecord_ShouldWriteEnsureApplication();
    bool                            ScriptRecord_PrepareRecordedLayout  ();
    bool                            ScriptRecord_Reset                  ();
    bool                            ScriptRecord_PrepareExisting        ();
    void                            ScriptRecord_Print                  (XCHAR* mask, ...);
    void                            ScriptRecord_PathForScript          (XPATH& path);
    void                            ScriptRecord_EscapeForJS            (XSTRING& source, XSTRING& target);
    bool                            ScriptRecord_NewSessionInScript     ();
    bool                            ScriptRecord_EraseCurrentScriptFile ();

    void                            Clean                               ();

    XTIMER*                         xtimerupdateconsole;
    XTIMER*                         xtimerscriptrun;

    XMUTEX*                         xmutexshowallstatus;

    SCRIPT*                         script;
    bool                            scriptsautorundone;

    bool                            scriptrecord_active;
    bool                            scriptrecord_timed;            // F2 wall-clock mode (vs F1)
    bool                            scriptrecord_appselected;
    bool                            scriptrecord_targetactivewas;  // last IsTargetInteractionActive (for pause log + delay reset)
    bool                            scriptrecord_mousewasdown;
    bool                            scriptrecord_rbuttonwasdown;
    bool                            scriptrecord_hotkeybusy;
    bool                            scriptrecord_btnwasdown[INPBUTTON_ID_LAST];
    XQWORD                          scriptrecord_holdtick[INPBUTTON_ID_LAST]; // independent hold clock (not steptimer)
    XSTRING                         scriptrecord_textpending;
    XSTRING                         scriptrecord_appname;
    XPATH                           scriptrecord_apppath;
    XSTRING                         scriptrecord_windowtitle;
    int                             scriptrecord_winx;
    int                             scriptrecord_winy;
    int                             scriptrecord_winw;
    int                             scriptrecord_winh;
    int                             scriptrecord_lastcursorx;
    int                             scriptrecord_lastcursory;
    void*                           scriptrecord_windowhandle;
    XTIMER*                         scriptrecord_steptimer;
    XVECTOR<ACTIONSCRIPTQA_SCRIPTRECORD_STEP*> scriptrecord_steps;
    XVECTOR<XSTRING*>               scriptrecord_existinglines;
    XVECTOR<ACTIONSCRIPTQA_SCRIPTRECORD_SESSION*> scriptrecord_sessions;
    XVECTOR<XSTRING*>               scriptrecord_ensurekeyswritten;
    bool                            scriptrecord_readymapwritten;
    XDWORD                          scriptrecord_sessionindex;
    XDWORD                          scriptrecord_timedsessionindex;
    XDWORD                          scriptrecord_nextbitmapindex;
    XDWORD                          scriptrecord_filesequence;     // Name001.js → 1, Name002.js → 2, ...
};

#pragma endregion


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
#pragma region FUNCTIONS_PROTOTYPES


#pragma endregion
