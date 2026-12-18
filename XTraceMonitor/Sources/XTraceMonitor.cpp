/**-------------------------------------------------------------------------------------------------------------------
*
* @file       XTraceMonitor.cpp
*
* @class      XTRACEMONITOR
* @brief      GEN graphical eXtended Trace Monitor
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XTraceMonitor.h"

#include "VersionFrameWork.h"

#include "XPath.h"
#include "XTimer.h"
#include "XFactory.h"
#include "XString.h"
#include "XSystem.h"
#include "XLog.h"
#include "XTranslation.h"
#include "XTranslation_GEN.h"
#include "XTrace.h"
#include "XFSMachine.h"

#include "GRP2DCanvas.h"
#include "GRPFrameRate.h"
#include "GRPScreenCFGChromes.h"
#include "GRPScreen.h"
#include "GRPViewPort.h"

#include <stdio.h>
#include <stdarg.h>
#include <functional>
#ifdef WINDOWS
#include <windows.h>
#endif
#include "GRPXEvent.h"

#include "INPManager.h"

#include "UI_XEvent.h"
#include "UI_Manager.h"
#include "UI_Layout.h"
#include "UI_Background.h"
#include "UI_Color.h"
#include "UI_Element.h"
#include "UI_Element_Text.h"
#include "UI_Element_TextBox.h"
#include "UI_Element_Form.h"
#include "UI_Element_RadioGroup.h"
#include "UI_Element_RadioButton.h"
#include "UI_Element_Console.h"
#include "UI_Element_PropertyList.h"
#include "UI_Element_Tree.h"
#include "UI_Element_Image.h"
#include "UI_Element_Option.h"
#include "UI_Element_Animation.h"
#include "UI_Element_Tooltip.h"
#include "UI_Skin.h"
#include "UI_SkinCanvas.h"
#include "UI_BoundaryLine.h"
#include "UI_Colors.h"
#include "UI_Style.h"
#include "UI_StyleSheet.h"
#include "GRP2DColor.h"

// Temporary A/B FPS probe (auto phases → fps_probe.log). Keep off unless measuring.
// Use #if XTM_FPS_PROBE (not #ifdef) — a defined-0 macro still passes #ifdef.
#define XTM_FPS_PROBE 0

#include "APPFlowLog.h"
#include "APPFlowExtended.h"
#ifdef APPFLOW_EXTENDED_INTERNETSTATUS_ACTIVE
#include "APPFlowExtended_InternetStatus.h"
#include "APPFlowInternetServices.h"
#endif

#include "DIOIP.h"
#include "DIODNSResolver.h"

#include "XTraceMonitor_CFG.h"
#include "XTraceMonitor_TranslateID.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

 APPLICATIONCREATEINSTANCE(XTRACEMONITOR, xtracemonitor)

#if XTM_FPS_PROBE
enum
{
  XTM_PROBE_PHASE_IDLE = 0,
  XTM_PROBE_PHASE_CLEAR_ALL_DIRT,
  XTM_PROBE_PHASE_TIP_MAP_DIRTY,
  XTM_PROBE_PHASE_GEO_FORMAT,
  XTM_PROBE_PHASE_DONE
};

static const int   XTM_PROBE_FRAMES_PER_PHASE = 120;
static const char* XTM_PROBE_PHASE_NAME[] =
{
  "IDLE",
  "CLEAR_ALL_DIRT_BEFORE_DRAW",
  "TIP_MAP_DIRTY_EVERY_FRAME",
  "GEO_FORMAT_EVERY_FRAME",
  "DONE"
};

static FILE*         xtm_probe_fp              = NULL;
static LARGE_INTEGER xtm_probe_freq            = {};
static int           xtm_probe_phase           = XTM_PROBE_PHASE_IDLE;
static int           xtm_probe_frames_in_phase = 0;
static int           xtm_probe_frames_total    = 0;
static double        xtm_probe_sum_fps         = 0.0;
static double        xtm_probe_sum_ms_input    = 0.0;
static double        xtm_probe_sum_ms_draw     = 0.0;
static double        xtm_probe_sum_ms_brand    = 0.0;
static double        xtm_probe_sum_ms_net      = 0.0;
static double        xtm_probe_sum_ms_geo      = 0.0;
static int           xtm_probe_sum_dirty_tip   = 0;
static int           xtm_probe_sum_dirty_tree  = 0;
static int           xtm_probe_sum_dirty_console = 0;
static int           xtm_probe_sum_dirty_brand = 0;
static int           xtm_probe_sum_dirty_net   = 0;
static int           xtm_probe_sum_dirty_total = 0;
static double        xtm_probe_sum_ms_rebuild = 0.0;
static double        xtm_probe_sum_ms_uiupd   = 0.0;
static double        xtm_probe_sum_ms_canvas  = 0.0;
static bool          xtm_probe_oneshot_done    = false;
static bool          xtm_probe_tip_armed       = false;
static int           xtm_probe_warmup_left     = 90;
static int           xtm_probe_sample_dirty_tip     = 0;
static int           xtm_probe_sample_dirty_tree    = 0;
static int           xtm_probe_sample_dirty_console = 0;
static int           xtm_probe_sample_dirty_brand   = 0;
static int           xtm_probe_sample_dirty_net     = 0;
static int           xtm_probe_sample_dirty_total   = 0;
static double        xtm_probe_ms_brand          = 0.0;
static double        xtm_probe_ms_net            = 0.0;
static double        xtm_probe_ms_rebuild        = 0.0;
static double        xtm_probe_ms_uiupd          = 0.0;
static double        xtm_probe_ms_canvas         = 0.0;
static char          xtm_probe_dirty_names[512] = "";

static double XTM_ProbeNowMs()
{
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  return 1000.0 * (double)now.QuadPart / (double)xtm_probe_freq.QuadPart;
}

static void XTM_ProbeLog(const char* fmt, ...)
{
  if(!xtm_probe_fp) return;
  va_list args;
  va_start(args, fmt);
  vfprintf(xtm_probe_fp, fmt, args);
  va_end(args);
  fflush(xtm_probe_fp);
}

static int XTM_ProbeDirty(XCHAR* name, UI_ELEMENT_TYPE type)
{
  UI_ELEMENT* el = GEN_USERINTERFACE.Element_Get(name, type);
  if(!el || !el->IsVisible()) return 0;
  return el->MustReDraw() ? 1 : 0;
}

static UI_ELEMENT_TOOLTIP* XTM_ProbeTip()
{
  return (UI_ELEMENT_TOOLTIP*)GEN_USERINTERFACE.Element_Get(NL("tree_geo_tip"), UI_ELEMENT_TYPE_TOOLTIP);
}

static void XTM_ProbeResetPhaseStats()
{
  xtm_probe_frames_in_phase     = 0;
  xtm_probe_sum_fps             = 0.0;
  xtm_probe_sum_ms_input        = 0.0;
  xtm_probe_sum_ms_draw         = 0.0;
  xtm_probe_sum_ms_brand        = 0.0;
  xtm_probe_sum_ms_net          = 0.0;
  xtm_probe_sum_ms_geo          = 0.0;
  xtm_probe_sum_dirty_tip       = 0;
  xtm_probe_sum_dirty_tree      = 0;
  xtm_probe_sum_dirty_console   = 0;
  xtm_probe_sum_dirty_brand     = 0;
  xtm_probe_sum_dirty_net       = 0;
  xtm_probe_sum_dirty_total     = 0;
  xtm_probe_sum_ms_rebuild      = 0.0;
  xtm_probe_sum_ms_uiupd        = 0.0;
  xtm_probe_sum_ms_canvas       = 0.0;
  xtm_probe_tip_armed           = false;
  xtm_probe_dirty_names[0]      = 0;
}

static void XTM_ProbeFlushPhase(GRPSCREEN* screen)
{
  if(xtm_probe_frames_in_phase < 1) return;
  const double n = (double)xtm_probe_frames_in_phase;
  XTM_ProbeLog("PHASE %s | frames=%d | avg_fps=%.2f | ms_input=%.3f | ms_draw=%.3f (canvas=%.3f rebuildUI=%.3f update=%.3f brand=%.3f net=%.3f) | ms_geo=%.3f | dirty_avg=%.1f | dirty(%%) tip=%.0f tree=%.0f console=%.0f brand=%.0f net=%.0f | names_sample=%s\n",
               XTM_PROBE_PHASE_NAME[xtm_probe_phase],
               xtm_probe_frames_in_phase,
               xtm_probe_sum_fps / n,
               xtm_probe_sum_ms_input / n,
               xtm_probe_sum_ms_draw / n,
               xtm_probe_sum_ms_canvas / n,
               xtm_probe_sum_ms_rebuild / n,
               xtm_probe_sum_ms_uiupd / n,
               xtm_probe_sum_ms_brand / n,
               xtm_probe_sum_ms_net / n,
               xtm_probe_sum_ms_geo / n,
               (double)xtm_probe_sum_dirty_total / n,
               100.0 * (double)xtm_probe_sum_dirty_tip / n,
               100.0 * (double)xtm_probe_sum_dirty_tree / n,
               100.0 * (double)xtm_probe_sum_dirty_console / n,
               100.0 * (double)xtm_probe_sum_dirty_brand / n,
               100.0 * (double)xtm_probe_sum_dirty_net / n,
               xtm_probe_dirty_names);
  (void)screen;
}

static int XTM_ProbeCountAllDirty(char* out_names, int out_cap)
{
  int total = 0;
  int used  = 0;
  if(out_names && out_cap > 0) out_names[0] = 0;

  XVECTOR<UI_LAYOUT*>* all = GEN_USERINTERFACE.Layouts_GetAll();
  if(!all) return 0;

  for(XDWORD li = 0; li < all->GetSize(); li++)
    {
      UI_LAYOUT* layout = all->Get(li);
      if(!layout || !layout->Elements_Get()) continue;
      XVECTOR<UI_ELEMENT*>* roots = layout->Elements_Get();
      for(XDWORD i = 0; i < roots->GetSize(); i++)
        {
          UI_ELEMENT* el = roots->Get(i);
          if(!el || !el->IsVisible() || !el->MustReDraw()) continue;
          total++;
          if(out_names && out_cap > 8 && el->GetName() && el->GetName()->Get())
            {
              char tmp[64];
              tmp[0] = 0;
              WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)el->GetName()->Get(), -1, tmp, (int)sizeof(tmp), NULL, NULL);
              int n = (int)strlen(tmp);
              if(n > 0 && used + n + 2 < out_cap)
                {
                  if(used) out_names[used++] = ',';
                  memcpy(out_names + used, tmp, (size_t)n);
                  used += n;
                  out_names[used] = 0;
                }
            }
        }
    }
  return total;
}

static void XTM_ProbeClearAllDirt()
{
  XVECTOR<UI_LAYOUT*>* all = GEN_USERINTERFACE.Layouts_GetAll();
  if(!all) return;
  for(XDWORD li = 0; li < all->GetSize(); li++)
    {
      UI_LAYOUT* layout = all->Get(li);
      if(!layout || !layout->Elements_Get()) continue;
      XVECTOR<UI_ELEMENT*>* roots = layout->Elements_Get();
      for(XDWORD i = 0; i < roots->GetSize(); i++)
        {
          UI_ELEMENT* el = roots->Get(i);
          if(!el) continue;
          el->SetMustReDraw(false);
          for(XDWORD c = 0; c < el->GetComposeElements()->GetSize(); c++)
            {
              UI_ELEMENT* ch = el->GetComposeElements()->Get(c);
              if(ch) ch->SetMustReDraw(false);
            }
        }
    }
}

static void XTM_ProbeApplyTipActions()
{
  UI_ELEMENT_TOOLTIP* tip = XTM_ProbeTip();
  if(!tip) return;

  if((xtm_probe_phase == XTM_PROBE_PHASE_IDLE) ||
     (xtm_probe_phase == XTM_PROBE_PHASE_CLEAR_ALL_DIRT) ||
     (xtm_probe_phase == XTM_PROBE_PHASE_GEO_FORMAT))
    {
      if(tip->IsVisible()) tip->Hide();
      tip->SetMustReDraw(false);
      return;
    }

  if(xtm_probe_phase == XTM_PROBE_PHASE_TIP_MAP_DIRTY)
    {
      const double tip_x = 40.0;
      const double tip_y = 280.0;
      XSTRING body;
      body.Format(NL("![IMAGE %s]\n8.8.8.8\nMadrid, ES\nOperador: probe-map"),
                  NL("staticmaps/map_-2.2038_-79.8819_240x140_z11.png"));
      if(tip->GetBoundaryLine())
        {
          tip->GetBoundaryLine()->width  = 240.0 + 12.0;
          tip->GetBoundaryLine()->height = 6.0 + 140.0 + 68.0 + 6.0;
        }
      tip->SetContent(body);
      GEN_USERINTERFACE.Element_PutToLastPositionLayout(tip);
      tip->SetMustReDraw(true);
      GEN_USERINTERFACE.Elements_SetToRedraw(tip);
      tip->ShowAt(tip_x, tip_y);
    }
}

static void XTM_ProbeBegin()
{
  if(xtm_probe_fp) return;
  QueryPerformanceFrequency(&xtm_probe_freq);
  xtm_probe_fp = fopen("fps_probe.log", "w");
  if(!xtm_probe_fp) return;
  XTM_ProbeLog("XTM FPS probe start\n");
  XTM_ProbeResetPhaseStats();
  XTM_ProbeLog("Entering phase %s\n", XTM_PROBE_PHASE_NAME[xtm_probe_phase]);
}

static bool XTM_ProbeFrameEnd(GRPSCREEN* screen,
                              double ms_input, double ms_draw, double ms_brand, double ms_net, double ms_geo)
{
  if(!xtm_probe_fp || !screen) return false;

  if(xtm_probe_warmup_left > 0)
    {
      xtm_probe_warmup_left--;
      if(xtm_probe_warmup_left == 0)
        {
          XTM_ProbeResetPhaseStats();
          XTM_ProbeLog("Warmup done — entering phase %s\n", XTM_PROBE_PHASE_NAME[xtm_probe_phase]);
        }
      return false;
    }

  float fps = 0.0f;
  if(screen->GetFrameRate()) fps = screen->GetFrameRate()->Get();

  xtm_probe_sum_dirty_tip     += xtm_probe_sample_dirty_tip;
  xtm_probe_sum_dirty_tree    += xtm_probe_sample_dirty_tree;
  xtm_probe_sum_dirty_console += xtm_probe_sample_dirty_console;
  xtm_probe_sum_dirty_brand   += xtm_probe_sample_dirty_brand;
  xtm_probe_sum_dirty_net     += xtm_probe_sample_dirty_net;
  xtm_probe_sum_dirty_total   += xtm_probe_sample_dirty_total;

  xtm_probe_frames_in_phase++;
  xtm_probe_frames_total++;
  xtm_probe_sum_fps        += (double)fps;
  xtm_probe_sum_ms_input   += ms_input;
  xtm_probe_sum_ms_draw    += ms_draw;
  xtm_probe_sum_ms_brand   += ms_brand;
  xtm_probe_sum_ms_net     += ms_net;
  xtm_probe_sum_ms_geo     += ms_geo;
  xtm_probe_sum_ms_rebuild += xtm_probe_ms_rebuild;
  xtm_probe_sum_ms_uiupd   += xtm_probe_ms_uiupd;
  xtm_probe_sum_ms_canvas  += xtm_probe_ms_canvas;

  if(xtm_probe_frames_in_phase >= XTM_PROBE_FRAMES_PER_PHASE)
    {
      XTM_ProbeFlushPhase(screen);
      xtm_probe_phase++;
      if(xtm_probe_phase >= XTM_PROBE_PHASE_DONE)
        {
          XTM_ProbeLog("PROBE COMPLETE after %d frames\n", xtm_probe_frames_total);
          fclose(xtm_probe_fp);
          xtm_probe_fp = NULL;
          return true; // caller should exit
        }
      XTM_ProbeResetPhaseStats();
      XTM_ProbeLog("Entering phase %s\n", XTM_PROBE_PHASE_NAME[xtm_probe_phase]);
    }
  return false;
}
#endif



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XTRACEMONITOR::XTRACEMONITOR()
* @brief      Constructor.
* @ingroup    UTILITIES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
XTRACEMONITOR::XTRACEMONITOR() :  XFSMACHINE(0)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XTRACEMONITOR::~XTRACEMONITOR()
* @brief      Destructor.
* @ingroup    UTILITIES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
XTRACEMONITOR::~XTRACEMONITOR()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::InitFSMachine()
* @brief      Initializes the finite state machine.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::InitFSMachine()
{
  if(!AddState( XTRACEMONITOR_XFSMSTATE_NONE        ,
                XTRACEMONITOR_XFSMEVENT_INI         , XTRACEMONITOR_XFSMSTATE_INI       ,
                XTRACEMONITOR_XFSMEVENT_END         , XTRACEMONITOR_XFSMSTATE_END       ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( XTRACEMONITOR_XFSMSTATE_INI         ,
                XTRACEMONITOR_XFSMEVENT_NONE        , XTRACEMONITOR_XFSMSTATE_NONE      ,
                XTRACEMONITOR_XFSMEVENT_END         , XTRACEMONITOR_XFSMSTATE_END       ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( XTRACEMONITOR_XFSMSTATE_END         ,
                XTRACEMONITOR_XFSMEVENT_NONE        , XTRACEMONITOR_XFSMSTATE_NONE      ,
                XTRACEMONITOR_XFSMEVENT_INI         , XTRACEMONITOR_XFSMSTATE_INI       ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::AppProc_Ini()
* @brief      Initializes the application process.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::AppProc_Ini()
{
  XSTRING string;

  //-------------------------------------------------------------------------------------------------

  {
    XSTRING nameapp  = APPLICATION_NAMEAPP;
    XSTRING namefile = APPLICATION_NAMEFILE;
    XSTRING owner    = APPLICATION_OWNER;

    GEN_SET_VERSION(nameapp.Get(), namefile.Get(), APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR, owner.Get(), APPLICATION_YEAROFCREATION)
    Application_GetName()->Set(nameapp);
  }

  SetInitOptions(APPFLOWGRAPHICS_INIOPTION_CREATEMAINSCREEN | APPFLOWGRAPHICS_INIOPTION_SHOWMAINSCREEN | APPFLOWGRAPHICS_INIOPTION_INPUT);

  //--------------------------------------------------------------------------------------------------

  XTRACE_SETAPPLICATIONNAME((*Application_GetName()));
  XTRACE_SETAPPLICATIONVERSION(APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR);
  XTRACE_SETAPPLICATIONID(string);

  //--------------------------------------------------------------------------------------------------

  GEN_XPATHSMANAGER.AdjustRootPathDefault(APPFLOW_DEFAULT_DIRECTORY_ROOT);

  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, APPFLOW_DEFAULT_DIRECTORY_GRAPHICS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_FONTS, APPFLOW_DEFAULT_DIRECTORY_FONTS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_UI_LAYOUTS, APPFLOW_DEFAULT_DIRECTORY_UI_LAYOUTS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_SCRAPERS, APPFLOW_DEFAULT_DIRECTORY_SCRAPERS);

  GEN_XPATHSMANAGER.CreateAllPathSectionOnDisk();

  //--------------------------------------------------------------------------------------------------

  InitFSMachine();

  //--------------------------------------------------------------------------------------

  xtimer = GEN_XFACTORY.CreateTimer();
  if(!xtimer) return false;

  netstatus_timer = GEN_XFACTORY.CreateTimer();
  if(!netstatus_timer) return false;

  //--------------------------------------------------------------------------------------

  { XPATH xpath;

    GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_ROOT, xpath);
    xpath.Slash_Add();
    xpath.Add(APPLICATION_NAMEFILE);
    xpath.Add(XTRANSLATION_NAMEFILEEXT);

    if(!GEN_XTRANSLATION.Ini(xpath))
      {
        return false;
      }
  }

  //--------------------------------------------------------------------------------------

  APPFLOW_CFG_SETAUTOMATICTRACETARGETS

  //--------------------------------------------------------------------------------------

  APPFLOW_EXTENDED.APPStart(&APPFLOW_CFG);

  //--------------------------------------------------------------------------------------

  SetEvent(XTRACEMONITOR_XFSMEVENT_INI);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::AppProc_FirstUpdate()
* @brief      Executes the first application update.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::AppProc_FirstUpdate()
{
  //--------------------------------------------------------------------------------------

  INPDEVICE* inpdevice;

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_KEYBOARD);
  if(inpdevice)
    {
      button[XTRACEMONITOR_BUTTON_ESC]         = inpdevice->GetButton(INPBUTTON_ID_ESCAPE);
      button[XTRACEMONITOR_BUTTON_A]           = inpdevice->GetButton(INPBUTTON_ID_A);
      button[XTRACEMONITOR_BUTTON_C]           = inpdevice->GetButton(INPBUTTON_ID_C);
      button[XTRACEMONITOR_BUTTON_CTRL_LEFT]   = inpdevice->GetButton(INPBUTTON_ID_CONTROL_LEFT);
      button[XTRACEMONITOR_BUTTON_CTRL_RIGHT]  = inpdevice->GetButton(INPBUTTON_ID_CONTROL_RIGHT);
      button[XTRACEMONITOR_BUTTON_SHIFT_LEFT]  = inpdevice->GetButton(INPBUTTON_ID_SHIFT_LEFT);
      button[XTRACEMONITOR_BUTTON_SHIFT_RIGHT] = inpdevice->GetButton(INPBUTTON_ID_SHIFT_RIGHT);
    }

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_MOUSE);
  if(inpdevice)
    {
      button[XTRACEMONITOR_BUTTON_MOUSE] = inpdevice->GetButton(INPBUTTON_ID_MOUSE_LEFT);
      cursor = inpdevice->GetCursor(0);
    }

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_TOUCHSCREEN);
  if(inpdevice)
    {
      button[XTRACEMONITOR_BUTTON_TOUCHSCREEN] = inpdevice->GetButton(INPBUTTON_ID_TOUCHSCREEN);
      cursor = inpdevice->GetCursor(0);
    }

  //--------------------------------------------------------------------------------------

  if(!Ini_UserInterface(true))
    {
      return false;
    }

  ApplySavedScreenGeometry();

  //--------------------------------------------------------------------------------------

  if(xtimer) xtimer->Reset();

  //--------------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::AppProc_Update()
* @brief      Executes the application update cycle.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::AppProc_Update()
{
  PersistScreenGeometryIfExiting();

  if(GetEvent()==XTRACEMONITOR_XFSMEVENT_NONE)
    {
      switch(GetCurrentState())
        {
          case XTRACEMONITOR_XFSMSTATE_NONE   : break;

          case XTRACEMONITOR_XFSMSTATE_INI    :
                                                {
                                                  if(showaboutboot_pending)
                                                    {
                                                      showaboutboot_pending = false;
                                                      form_about.Show(true);
                                                    }

                                                  form_cfg.Tick();
                                                  form_filters.Tick();
                                                  form_about.Tick();
                                                  form_dyndns.Tick();

                                                  traceserver.Pump();

#if XTM_FPS_PROBE
                                                  XTM_ProbeBegin();
                                                  if(!xtm_probe_oneshot_done)
                                                    {
                                                      xtm_probe_oneshot_done = true;
                                                      XSTRING body;
                                                      const double t0 = XTM_ProbeNowMs();
                                                      for(int i = 0; i < 500; i++) geoip.FormatTooltipText(0x08080808, body);
                                                      const double t1 = XTM_ProbeNowMs();
                                                      XTM_ProbeLog("ONESHOT FormatTooltipText(missingIP) x500 = %.3f ms (%.3f us/call)\n", t1 - t0, (t1 - t0) * 1000.0 / 500.0);

                                                      UI_ELEMENT_TOOLTIP* tip = XTM_ProbeTip();
                                                      if(tip)
                                                        {
                                                          XSTRING text_body; text_body = NL("8.8.8.8\nMadrid, ES\nOperador: probe");
                                                          const double a0 = XTM_ProbeNowMs();
                                                          for(int i = 0; i < 200; i++) tip->SetContent(text_body);
                                                          const double a1 = XTM_ProbeNowMs();
                                                          XTM_ProbeLog("ONESHOT Tip.SetContent(text) x200 = %.3f ms (%.3f us/call)\n", a1 - a0, (a1 - a0) * 1000.0 / 200.0);

                                                          XSTRING map_body;
                                                          map_body.Format(NL("![IMAGE %s]\n8.8.8.8\nMadrid, ES\nOperador: probe"),
                                                                          NL("staticmaps/map_-2.2038_-79.8819_240x140_z11.png"));
                                                          const double b0 = XTM_ProbeNowMs();
                                                          for(int i = 0; i < 50; i++) tip->SetContent(map_body);
                                                          const double b1 = XTM_ProbeNowMs();
                                                          XTM_ProbeLog("ONESHOT Tip.SetContent(map markup) x50 = %.3f ms (%.3f us/call)\n", b1 - b0, (b1 - b0) * 1000.0 / 50.0);
                                                          tip->Hide();
                                                          tip->SetMustReDraw(false);
                                                        }
                                                    }
                                                  double ms_geo = 0.0;
                                                  if(xtm_probe_phase == XTM_PROBE_PHASE_GEO_FORMAT)
                                                    {
                                                      XSTRING body;
                                                      const double g0 = XTM_ProbeNowMs();
                                                      geoip.FormatTooltipText(0x08080808, body);
                                                      ms_geo = XTM_ProbeNowMs() - g0;
                                                    }
                                                  XTM_ProbeApplyTipActions();
#endif

                                                  // Saturation sparkline keeps sampling/painting under modals (background).
                                                  // InternetStatus still skips while modal (TextBackdrop path).
                                                  // SatChart before InternetStatus so both share the same 1 Hz window
                                                  // (InternetStatus_Update resets netstatus_timer when due; SatChart
                                                  // resets it itself when the modal suppresses InternetStatus).
                                                  SatChart_Update(false);
                                                  if(!GEN_USERINTERFACE.Element_IsModalActive())
                                                    {
                                                      InternetStatus_Update(false);
                                                    }

#if XTM_FPS_PROBE
                                                  const double t_input0 = XTM_ProbeNowMs();
#endif
                                                  UpdateInput();
                                                  // Console fill wipes its rect; re-arm the follow overlay only when
                                                  // the console itself will repaint (every-frame dirty baked scrollbar ghosts).
                                                  if(gui_console.GetElement() && gui_console.GetElement()->MustReDraw())
                                                    {
                                                      gui_console.RefreshTrackOverlay();
                                                    }
#if XTM_FPS_PROBE
                                                  const double ms_input = XTM_ProbeNowMs() - t_input0;
                                                  // Re-apply tip after UpdateGeoTooltip so probe owns tip state.
                                                  XTM_ProbeApplyTipActions();
                                                  const double t_draw0 = XTM_ProbeNowMs();
#endif
                                                  DrawFrame();
#if XTM_FPS_PROBE
                                                  const double ms_draw = XTM_ProbeNowMs() - t_draw0;
#endif
                                                  GetMainScreen()->UpdateViewports();

                                                  // Modal armed in the click handler: present for a few idle frames,
                                                  // snapshot on UI, write on a worker (UI keeps pumping — no ANR),
                                                  // then Hide when PollAsyncSave completes.
                                                  if(save_pending && !save_writing)
                                                    {
                                                      if(save_hold_frames > 0)
                                                        {
                                                          save_hold_frames--;
                                                        }
                                                       else if(!form_save.BeginAsyncSave())
                                                        {
                                                          save_pending = false;
                                                          form_save.Hide();
                                                          OpStatus_Log(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_OPSTATUS_SAVE_CONSOLE_ERR);
                                                        }
                                                       else
                                                        {
                                                          save_writing = true;
                                                        }
                                                    }
                                                  if(save_writing)
                                                    {
                                                      bool    ok = false;
                                                      XSTRING saved_name;
                                                      if(form_save.PollAsyncSave(ok, saved_name))
                                                        {
                                                          save_writing = false;
                                                          save_pending = false;
                                                          form_save.Hide();
                                                          if(ok) OpStatus_Log(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_OPSTATUS_SAVE_CONSOLE_OK, saved_name.Get());
                                                           else  OpStatus_Log(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_OPSTATUS_SAVE_CONSOLE_ERR);
                                                        }
                                                    }

#if XTM_FPS_PROBE
                                                  if(XTM_ProbeFrameEnd(GetMainScreen(), ms_input, ms_draw, xtm_probe_ms_brand, xtm_probe_ms_net, ms_geo))
                                                    {
                                                      exitapp = true;
                                                    }
#endif

                                                  if(exitapp)
                                                    {
                                                      PersistScreenGeometryToCFG();
                                                      screen_geometry_persisted = true;
                                                      SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                                                      exitapp = false;
                                                    }
                                                }
                                                break;

          case XTRACEMONITOR_XFSMSTATE_END    : break;

        }
    }
   else
    {
      if(GetEvent()<XTRACEMONITOR_LASTEVENT)
        {
          CheckTransition();

          switch(GetCurrentState())
            {
              case XTRACEMONITOR_XFSMSTATE_NONE  : break;

              case XTRACEMONITOR_XFSMSTATE_INI   : break;

              case XTRACEMONITOR_XFSMSTATE_END   : break;
            }
        }
    }

  PersistScreenGeometryIfExiting();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::AppProc_End()
* @brief      Ends the application process.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::AppProc_End()
{
  //--------------------------------------------------------------------------------------

  SetCurrentState(XTRACEMONITOR_XFSMSTATE_END);

  //--------------------------------------------------------------------------------------

  // Geometry must already be persisted in AppProc_Update: APPFLOWGRAPHICS::End deletes
  // mainscreen before AppProc_End runs.

  //--------------------------------------------------------------------------------------

  traceserver.End();
  geoip.End();

  Ini_UserInterface(false);

  //--------------------------------------------------------------------------------------

  if(xtimer)
    {
      GEN_XFACTORY.DeleteTimer(xtimer);
      xtimer = NULL;
    }

  if(netstatus_timer)
    {
      GEN_XFACTORY.DeleteTimer(netstatus_timer);
      netstatus_timer = NULL;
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
* @fn         bool XTRACEMONITOR::UpdateInput()
* @brief      Updates the application input state.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::UpdateInput()
{
  int height = GetMainScreen()->GetHeight();

  static int cursor_x = 0;
  static int cursor_y = 0;

  int  now_cursor_x = 0;
  int  now_cursor_y = 0;
  bool bar_owned    = false;
  bool edit_owned   = false;

  if(cursor)
    {
      now_cursor_x = (int)cursor->GetX();
      now_cursor_y = (int)height - (int)cursor->GetY();

      if(cursor->GetMotion()->IsReadyToTest(50))
        {
          cursor->GetMotion()->InvertYAxis(height);

          GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_CURSOR_MOTION, cursor->GetMotion());

          cursor->GetMotion()->Reset();
        }
       else if(cursor->GetMotion()->GetNPoints() < 50)
        {
          bool changed = false;

          if(cursor_x != now_cursor_x)
            {
              cursor_x = now_cursor_x;
              changed  = true;
            }

          if(cursor_y != now_cursor_y)
            {
              cursor_y = now_cursor_y;
              changed  = true;
            }

          if(changed)
            {
              GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_CURSOR_MOVE, cursor_x, cursor_y);
            }

          bool mouseheld = (button[XTRACEMONITOR_BUTTON_MOUSE] && button[XTRACEMONITOR_BUTTON_MOUSE]->IsPressed());
          bool shiftdown = (button[XTRACEMONITOR_BUTTON_SHIFT_LEFT]  && button[XTRACEMONITOR_BUTTON_SHIFT_LEFT]->IsPressed()) ||
                           (button[XTRACEMONITOR_BUTTON_SHIFT_RIGHT] && button[XTRACEMONITOR_BUTTON_SHIFT_RIGHT]->IsPressed());

          if(mouseheld)
            {
              bar_owned = GEN_USERINTERFACE.ScrollBar_OnPointer(now_cursor_x, now_cursor_y, true);
              if(!bar_owned)
                {
                  edit_owned = GEN_USERINTERFACE.EditText_OnPointer(now_cursor_x, now_cursor_y, true);
                }
              if(bar_owned || edit_owned)
                {
                  cursor->GetMotion()->Reset();
                }
               else if(!GEN_USERINTERFACE.Element_IsModalActive() &&
                       (shiftdown || gui_console.HitTest(now_cursor_x, now_cursor_y)))
                {
                  // Click-drag (or Shift-drag) selects a contiguous range of console lines.
                  gui_console.HandleSelection(now_cursor_x, now_cursor_y, shiftdown, true);
                  cursor->GetMotion()->Reset();
                }
            }
           else
            {
              bar_owned  = GEN_USERINTERFACE.ScrollBar_OnPointer(cursor_x, cursor_y, false);
              edit_owned = GEN_USERINTERFACE.EditText_OnPointer(cursor_x, cursor_y, false);
              gui_console.EndSelectionDrag();
            }

          if(button[XTRACEMONITOR_BUTTON_TOUCHSCREEN])
            {
              if(button[XTRACEMONITOR_BUTTON_TOUCHSCREEN]->IsPressed())
                {
                  GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_CURSOR_MOVE, cursor_x, cursor_y);
                  if(GEN_USERINTERFACE.ScrollBar_OnPointer(cursor_x, cursor_y, true))
                    {
                      cursor->GetMotion()->Reset();
                    }
                   else if(GEN_USERINTERFACE.EditText_OnPointer(cursor_x, cursor_y, true))
                    {
                      cursor->GetMotion()->Reset();
                    }
                   else
                    {
                      gui_console.ArmTrackButtonSelection(cursor_x, cursor_y);
                      GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, cursor_x, cursor_y);
                      cursor->GetMotion()->Reset();
                    }
                }
               else
                {
                  GEN_USERINTERFACE.ScrollBar_OnPointer(cursor_x, cursor_y, false);
                  GEN_USERINTERFACE.EditText_OnPointer(cursor_x, cursor_y, false);
                }
            }
        }

      if(button[XTRACEMONITOR_BUTTON_MOUSE] && button[XTRACEMONITOR_BUTTON_MOUSE]->IsPressedWithRelease())
        {
          int click_x = now_cursor_x;
          int click_y = now_cursor_y;
          bool shiftdown = (button[XTRACEMONITOR_BUTTON_SHIFT_LEFT]  && button[XTRACEMONITOR_BUTTON_SHIFT_LEFT]->IsPressed()) ||
                           (button[XTRACEMONITOR_BUTTON_SHIFT_RIGHT] && button[XTRACEMONITOR_BUTTON_SHIFT_RIGHT]->IsPressed());

          // A follow-button face stays preselected after the pointer leaves. Drop that hover
          // before this click is dispatched, unless the click is on the button itself.
          gui_console.ArmTrackButtonSelection(click_x, click_y);

          // If the motion branch did not run (or stalled), end the EditText gesture here.
          if(!edit_owned)
            {
              edit_owned = GEN_USERINTERFACE.EditText_OnPointer(click_x, click_y, false);
            }

          gui_console.EndSelectionDrag();

          if(GEN_USERINTERFACE.Element_IsModalActive())
            {
              if(form_about.IsVisible() && form_about.GenUrl_HitTest(click_x, click_y))
                {
                  form_about.OpenGenFrameworkPage();
                }
               else if(!bar_owned && !edit_owned)
                {
                  gui_console.ArmTrackButtonSelection(click_x, click_y);
                  GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, click_x, click_y);
                }
            }
           else if(OpStatus_HitTest(click_x, click_y))
            {
              OpStatus_OnClick();
            }
           else if(form_about.BrandToolbar_HitTest(click_x, click_y))
            {
              form_about.Show(true);
            }
           else if(!bar_owned && !edit_owned && gui_console.HitTestTrackButton(click_x, click_y))
            {
              // Session follow overlay (console top-right); before tree so the button wins the hit.
              GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, click_x, click_y);
            }
           else if(gui_tree.HandleClick(click_x, click_y))
            {
              // Tree owns the click (select / expand); do not forward as generic UI selection.
            }
           else if(!bar_owned && !edit_owned && gui_console.HandleSelection(click_x, click_y, shiftdown, false))
            {
              // Console line selection (click / Shift+click).
            }
           else if(!bar_owned && !edit_owned)
            {
              gui_console.ArmTrackButtonSelection(click_x, click_y);
              GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, click_x, click_y);
            }

          if(cursor) cursor->GetMotion()->Reset();
        }
    }

  // Console clipboard: Ctrl+A select all, Ctrl+C copy selection (or whole buffer if none).
  if(!GEN_USERINTERFACE.Element_IsModalActive() && !GEN_USERINTERFACE.EditText_HasFocus())
    {
      const bool ctrl_down = (button[XTRACEMONITOR_BUTTON_CTRL_LEFT]  && button[XTRACEMONITOR_BUTTON_CTRL_LEFT]->IsPressed()) ||
                             (button[XTRACEMONITOR_BUTTON_CTRL_RIGHT] && button[XTRACEMONITOR_BUTTON_CTRL_RIGHT]->IsPressed());

      if(ctrl_down && button[XTRACEMONITOR_BUTTON_A] && button[XTRACEMONITOR_BUTTON_A]->IsPressedWithRelease())
        {
          gui_console.SelectAll();
        }

      if(ctrl_down && button[XTRACEMONITOR_BUTTON_C] && button[XTRACEMONITOR_BUTTON_C]->IsPressedWithRelease())
        {
          gui_console.CopySelection();
        }
    }

  OpStatus_UpdateInput();

  if(opstatus_form)
    {
      XDWORD visible = 1;
      if(opstatus_expanded && (opstatus_count > 1))
        {
          visible = opstatus_count;
          if(visible < 1) visible = 1;
          if(visible > XTRACEMONITOR_OPSTATUS_MAXLINES) visible = XTRACEMONITOR_OPSTATUS_MAXLINES;
        }
      OpStatus_ApplyGeometry(visible);
      // Keep console bottom glued above live opstatus height (expand/collapse / line_h lock).
      Layout_ApplyConsoleAboveOpStatus(true);
      if(opstatus_expanded && (opstatus_count > 1)) GEN_USERINTERFACE.Element_PutToLastPositionLayout(opstatus_form);

      if((opstatus_line_h < 1.0f) && opstatus_text)
        {
          opstatus_text->SetMustReDraw(true);
          GEN_USERINTERFACE.Elements_SetToRedraw(opstatus_form, true);
        }
    }

  if(!GEN_USERINTERFACE.ScrollBar_IsDragging())
    {
      gui_varstatus.UpdateSplitter();
    }

  // Public-IP geo tooltip: stay while over the IP row or the tip; hide on leave / click.
  if(cursor && !GEN_USERINTERFACE.Element_IsModalActive())
    {
      gui_tree.UpdateGeoTooltip(now_cursor_x, now_cursor_y, false);
    }

  if(button[XTRACEMONITOR_BUTTON_ESC])
    {
      if(button[XTRACEMONITOR_BUTTON_ESC]->IsPressedWithRelease())
        {
          if(GEN_USERINTERFACE.EditText_HasFocus())
            {
              GEN_USERINTERFACE.EditText_ClearFocus(true);
            }
           else
            {
              //PersistScreenGeometryToCFG();
              //screen_geometry_persisted = true;
              //SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Ini_Graphics(GRPSCREEN* screen)
* @brief      Initializes the graphics subsystem.
* @ingroup    UTILITIES
*
* @param[in]  screen : Screen where the graphics or user interface resources are created.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Ini_Graphics(GRPSCREEN* screen)
{
  if(!screen)
    {
      return false;
    }

  {
    XSTRING title;

    title = TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_WINDOW_TITLE);

    screen->GetTitle()->Set(title.Get());
  }

  screen->SetDesktopScreenSelected(GRPSCREENTYPE_DESKTOP_MAIN);

  int pos_x = 0;
  int pos_y = 0;
  int size_w = XTRACEMONITOR_WINDOW_WIDTH;
  int size_h = XTRACEMONITOR_WINDOW_HEIGHT;

  #ifdef ANDROID
  // XTM Android only: fill the device display. MainProcANDROID seeds
  // GetMaxWidth/Height from ANativeWindow before SCREEN_CREATING. Other GEN
  // Android apps (UI_System) keep a fixed design canvas + GLES letterbox.
  if(screen->GetMaxWidth()  > 0) size_w = (int)screen->GetMaxWidth();
  if(screen->GetMaxHeight() > 0) size_h = (int)screen->GetMaxHeight();
  #else
  // Desktop: restore saved geometry from the shipped assets .ini.
  XTRACEMONITOR_CFG& cfg = XTRACEMONITOR_CFG::GetInstance(false);
  int saved_x = 0;
  int saved_y = 0;
  if(cfg.ParseSavedScreenPosition(saved_x, saved_y))
    {
      pos_x = saved_x;
      pos_y = saved_y;
    }

  int saved_w = 0;
  int saved_h = 0;
  if(cfg.ParseSavedScreenSize(saved_w, saved_h))
    {
      size_w = saved_w;
      size_h = saved_h;
    }
  #endif

  screen->SetPosition(pos_x, pos_y);
  screen->SetWidth((XDWORD)size_w);
  screen->SetHeight((XDWORD)size_h);

  UserInterface_CFGChromes(screen);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::ApplySavedScreenGeometry()
* @brief      Moves/resizes the live main window from CFG savedscreenposition / savedscreensize.
* @ingroup    UTILITIES
*
* @return     bool : true if any geometry was applied; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::ApplySavedScreenGeometry()
{
  #ifdef ANDROID
  return false;
  #else
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false;

  XTRACEMONITOR_CFG& cfg = XTRACEMONITOR_CFG::GetInstance(false);
  bool applied = false;

  int saved_x = 0;
  int saved_y = 0;
  if(cfg.ParseSavedScreenPosition(saved_x, saved_y))
    {
      if(screen->Set_Position(saved_x, saved_y))
        {
          applied = true;
        }
    }

  int saved_w = 0;
  int saved_h = 0;
  if(cfg.ParseSavedScreenSize(saved_w, saved_h))
    {
      int cur_w = (int)screen->GetWidth();
      int cur_h = (int)screen->GetHeight();
      if((cur_w != saved_w) || (cur_h != saved_h))
        {
                  if(screen->Resize(saved_w, saved_h))
            {
              applied = true;
              Layout_ApplyFlexibleResize(true);
            }
        }
    }

  return applied;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::PersistScreenGeometryToCFG()
* @brief      Writes live main-window position/size into CFG when the matching save flags are on.
* @note       Must run while GetMainScreen() is still valid. APPFLOWGRAPHICS::End deletes it before AppProc_End.
* @ingroup    UTILITIES
*
* @return     bool : true if CFG was saved; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::PersistScreenGeometryToCFG()
{
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false;

  XTRACEMONITOR_CFG& cfg = XTRACEMONITOR_CFG::GetInstance(false);
  bool dirty = false;

  if(cfg.GetSaveScreenPosition())
    {      
      int x = screen->GetPositionX();
      int y = screen->GetPositionY();
      int live_x = 0;
      int live_y = 0;

      if(screen->Get_Position(live_x, live_y))
        {         
          if((live_x > -30000) && (live_x < 30000) && (live_y > -30000) && (live_y < 30000))
            {
              x = live_x;
              y = live_y;
            }
        }

      cfg.SetSavedScreenPosition(x, y);
      dirty = true;
    }

  if(cfg.GetSaveScreenSize())
    {
      int w = (int)screen->GetWidth();
      int h = (int)screen->GetHeight();
      int cw = 0;
      int ch = 0;

      if(screen->GetClientSize(cw, ch) && (cw >= XTRACEMONITOR_WINDOW_WIDTH) && (ch >= XTRACEMONITOR_WINDOW_HEIGHT))
        {
          w = cw;
          h = ch;
        }

      cfg.SetSavedScreenSize(w, h);
      dirty = true;
    }

  if(!dirty) return false;
  return cfg.Save();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XTRACEMONITOR::PersistScreenGeometryIfExiting()
* @brief      One-shot persist when exit has been requested and the main screen is still alive.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
void XTRACEMONITOR::PersistScreenGeometryIfExiting()
{
  if(screen_geometry_persisted) return;
  if(GetExitType() == APPFLOWBASE_EXITTYPE_UNKNOWN) return;

  PersistScreenGeometryToCFG();
  screen_geometry_persisted = true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Ini_Canvas(GRPSCREEN* screen)
* @brief      Initializes the canvas resources.
* @ingroup    UTILITIES
*
* @param[in]  screen : Screen where the graphics or user interface resources are created.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Ini_Canvas(GRPSCREEN* screen)
{
  if(!screen)
    {
      return false;
    }

  bool status = screen->CreateViewport(GRPVIEWPORT_ID_MAIN, 0.0f, 0.0f, (float)screen->GetWidth(), (float)screen->GetHeight(), 0, 0, screen->GetWidth(), screen->GetHeight());
  if(status)
    {
      GRPVIEWPORT* viewport = screen->GetViewport(GRPVIEWPORT_ID_MAIN);
      if(viewport)
        {
          viewport->SetMinSize((float)XTRACEMONITOR_WINDOW_WIDTH, (float)XTRACEMONITOR_WINDOW_HEIGHT);
          viewport->SetMaxSize(3840.0f, 2160.0f);
        }
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Ini_UserInterface(bool on)
* @brief      Initializes or ends the user interface.
* @ingroup    UTILITIES
*
* @param[in]  on : true to enable the operation; false to disable it.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Ini_UserInterface(bool on)
{
  if(!on)
    {
      gui_console.Detach();
      gui_varstatus.Detach();
      gui_tree.Detach();
      opstatus_form             = NULL;
      opstatus_text             = NULL;
      brand_monitor             = NULL;
      brand_repair_frames       = 0;

      if(opstatus_click_timer)
        {
          GEN_XFACTORY.DeleteTimer(opstatus_click_timer);
          opstatus_click_timer = NULL;
        }

      GRPSCREEN* screen = GetMainScreen();
      if(screen) UnSubscribeEvent(GRPXEVENT_TYPE_SCREEN_CHANGESIZE, screen);

      GEN_USERINTERFACE.SubscribeOutputEvents(false, this, &GEN_USERINTERFACE.GetInstance());
      GEN_USERINTERFACE.SubscribeInputEvents(false);
      GEN_USERINTERFACE.DelInstance();

      return true;
    }

  GRPSCREEN*    screen    = NULL;
  GRPVIEWPORT*  viewport  = NULL;
  GRP2DCANVAS*  canvas    = NULL;
  XPATH         xpath;

  screen = GetMainScreen();
  if(!screen)
    {
      return false;
    }

  viewport = screen->GetViewport(0);
  if(!viewport)
    {
      return false;
    }

  canvas = viewport->GetCanvas();
  if(!canvas)
    {
      return false;
    }

  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_UI_LAYOUTS, xpath);
  xpath.Slash_Add();
  xpath.Add(NL("xtracemonitor/xtracemonitor.xml"));

  if(!GEN_USERINTERFACE.Load(xpath, screen, 0))
    {
      return false;
    }

  GEN_USERINTERFACE.SubscribeInputEvents(true);
  GEN_USERINTERFACE.SubscribeOutputEvents(true, this, &GEN_USERINTERFACE.GetInstance());

  SubscribeEvent(GRPXEVENT_TYPE_SCREEN_CHANGESIZE, screen);

  GEN_USERINTERFACE.Layout_PutBackground();
  GEN_USERINTERFACE.Elements_SetToRedraw();

  gui_console.SetOwner(this);
  if(!gui_console.Resolve())
    {
      return false;
    }

  if(!gui_console.SeedStartupLines())
    {
      return false;
    }

  gui_varstatus.SetOwner(this);
  if(!gui_varstatus.Resolve())
    {
      return false;
    }

  if(!gui_varstatus.Seed())
    {
      return false;
    }

  gui_tree.SetOwner(this);
  if(!gui_tree.Resolve())
    {
      return false;
    }

  if(!gui_tree.Seed())
    {
      return false;
    }

  if(!gui_tree.Stats_Resolve())
    {
      return false;
    }

  if(!gui_tree.Tooltip_Resolve())
    {
      return false;
    }

  geoip.SetOwner(this);
  if(XTRACEMONITOR_CFG::GetInstance(false).GetGeolocalizationPublicIP())
    {
      geoip.Ini();
      origins.QueuePublicIPGeolocation();
    }

  BrandMonitor_Resolve();

  if(!InternetStatus_Resolve())
    {
      return false;
    }

  if(GetMainScreen())
    {
      const double sw = (double)GetMainScreen()->GetWidth();
      InternetStatus_ApplyGeometry(sw);
      SatChart_ApplyGeometry(sw);
    }
  InternetStatus_Update(true);
  SatChart_Update(true);

  if(!OpStatus_Resolve())
    {
      return false;
    }

  form_cfg.SetOwner(this);
  if(!form_cfg.Resolve())
    {
      return false;
    }

  form_filters.SetOwner(this);
  if(!form_filters.Resolve())
    {
      return false;
    }

  form_about.SetOwner(this);
  if(!form_about.Resolve())
    {
      return false;
    }

  form_save.SetOwner(this);
  if(!form_save.Resolve())
    {
      return false;
    }

  form_dyndns.SetOwner(this);
  if(!form_dyndns.Resolve())
    {
      return false;
    }

  ApplyColorTheme(XTRACEMONITOR_CFG::GetInstance(false).GetColorTheme());
  // ApplyColorTheme re-validates secondary layout page fills; Show() invalidates again.

  workingmode = true;

  Toolbar_ApplyRunStopVisibility();
  Toolbar_ApplyFilterBtnVisibility();

  // Seed modal group titles + fit legends/netstatus for the startup language (e.g. default chi).
  UserInterface_AfterLanguageChange();

  traceserver.SetOwner(this);
  traceserver.SetHighPriority(true);
  traceserver.Ini();

  Chrome_ApplyAndroidConstraints();

  OpStatus_Log(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_OPSTATUS_READY);

  // Defer About until the app is in AppProc_Update (main window already up and running).
  showaboutboot_pending = XTRACEMONITOR_CFG::GetInstance(false).GetShowAboutBoot();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Chrome_ApplyAndroidConstraints()
* @brief      Android-only: keep minimize/maximize visible but deactivated (deactive face + no hit/preselect).
* @ingroup    UTILITIES
*
* @return     bool : true if chrome was adjusted; false if not Android or chrome missing.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Chrome_ApplyAndroidConstraints()
{
  #if !defined(ANDROID) || !defined(GRP_SCREEN_CUSTOMCHROMES_ACTIVE)
  return false;
  #else
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false;

  UI_LAYOUT* chrome = GEN_USERINTERFACE.Layouts_Get(NL("chrome"));
  if(!chrome) chrome = screen->GetCFGChromesLayout();
  if(!chrome) return false;

  // Stay in the caption, show selectablestatus="deactive" faces
  // (icon_minimized/maximized_deactivated.svg), and skip chrome hit-test / UI preselect
  // (both gate on IsActive) — same contract as chrome language when translation is off.
  auto deactivate = [](UI_ELEMENT* element) -> bool
    {
      if(!element) return false;
      element->SetVisible(true);
      element->SetActive(false);
      element->SetPreSelect(false);
      element->SetSelected(false);
      element->SetMustReDraw(true);
      return true;
    };

  bool adjusted = false;
  if(deactivate(chrome->Elements_Get(UI_ELEMENT_CHROMEROLE_MINIMIZE))) adjusted = true;
  if(deactivate(chrome->Elements_Get(UI_ELEMENT_CHROMEROLE_MAXIMIZE))) adjusted = true;
  if(!adjusted) return false;

  chrome->Elements_SetToRedraw();
  if(brand_repair_frames < 5) brand_repair_frames = 5;
  return true;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::DrawFrame()
* @brief      Draws the current frame.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::DrawFrame()
{
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false;

  GRPVIEWPORT* viewport = NULL;
  GRP2DCANVAS* canvas   = NULL;
  bool         status   = false;

  viewport = screen->GetViewport(GRPVIEWPORT_ID_MAIN);
  if(viewport)
    {
      canvas = viewport->GetCanvas();
      if(canvas)
        {
          status = true;
        }
    }

  if(!status)
    {
      return false;
    }

  if((screen->GetWidth() < 32) || (screen->GetHeight() < 32))
    {
      return true;
    }


  int live_w = (int)screen->GetWidth();
  int live_h = (int)screen->GetHeight();
  bool size_relaid = false;
  bool size_mismatch = ((live_w != layout_applied_w) || (live_h != layout_applied_h));
  if(size_mismatch)
    {
      Layout_ApplyFlexibleResize(true);
      size_relaid = true;
      resize_recover_frames = 3;
     
      canvas->DeleteAllRebuildAreas();
      canvas->SetClipBox(0.0, 0.0, (double)(live_w > 0 ? live_w - 1 : 0), (double)(live_h > 0 ? live_h - 1 : 0));
    }
  else if(resize_recover_frames > 0)
    {
      GEN_USERINTERFACE.Layout_PutBackground();
      GEN_USERINTERFACE.Elements_SetToRedraw();
      size_relaid = true;
      resize_recover_frames--;
    }

  if(chrome_theme_dirty)
    {
      XTRACEMONITOR_CFG& cfgtheme = XTRACEMONITOR_CFG::GetInstance(false);
      const bool light = (cfgtheme.ResolveColorTheme(cfgtheme.GetColorTheme()) == XTRACEMONITOR_CFG_COLORTHEME_LIGHT);
      if(ApplyColorTheme_RefreshChrome(light))
        {
          if(GEN_USERINTERFACE.Layouts_Get(NL("chrome")))
            {
              UI_LAYOUT* chrome = GEN_USERINTERFACE.Layouts_Get(NL("chrome"));
              if(chrome && chrome->GetSkin() && chrome->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
                ((UI_SKINCANVAS*)chrome->GetSkin())->InvalidateCompositionCaches();
              chrome->Elements_SetToRedraw();
            }
          chrome_theme_dirty = false;
          if(netstatus_repair_frames < 5) netstatus_repair_frames = 5;
          if(sat_repair_frames < 5) sat_repair_frames = 5;
          if(brand_repair_frames < 5) brand_repair_frames = 5;
        }
    }

  if(size_relaid && (netstatus_repair_frames < 5))
    {
      netstatus_repair_frames = 5;
    }
  if(size_relaid && (sat_repair_frames < 5))
    {
      sat_repair_frames = 5;
    }
  if(size_relaid && (brand_repair_frames < 5))
    {
      brand_repair_frames = 5;
    }

#ifdef DEBUG_ACTIVE
  canvas->ReleaseDrawFramerate();
#endif

#if XTM_FPS_PROBE
  const double t_canvas0 = XTM_ProbeNowMs();
#endif
  if(!size_relaid) canvas->RebuildAllAreas();
#if XTM_FPS_PROBE
  xtm_probe_ms_canvas = XTM_ProbeNowMs() - t_canvas0;
#endif

#ifdef DEBUG_ACTIVE
  // Right edge, 6 px margin; same baseline height as before (screen height - 7).
  canvas->DrawFramerate(screen, GRP2DCANVASTYPE_DRAWFRAMERATE_ADJUSTSCREEN, (double)(screen->GetHeight() - 7));
#endif

#if XTM_FPS_PROBE
  if((xtm_probe_frames_in_phase == 0) && (xtm_probe_warmup_left == 0) &&
     ((xtm_probe_phase == XTM_PROBE_PHASE_IDLE) || (xtm_probe_phase == XTM_PROBE_PHASE_CLEAR_ALL_DIRT)))
    {
      char before_names[512];
      const int before_n = XTM_ProbeCountAllDirty(before_names, (int)sizeof(before_names));
      XTM_ProbeLog("%s pre-propagate dirty_count=%d names=%s\n", XTM_PROBE_PHASE_NAME[xtm_probe_phase], before_n, before_names);
    }
  if(xtm_probe_phase == XTM_PROBE_PHASE_CLEAR_ALL_DIRT)
    {
      XTM_ProbeClearAllDirt();
    }
  const double t_rebuild0 = XTM_ProbeNowMs();
#endif
  GEN_USERINTERFACE.Elements_RebuildDrawAreas();
#if XTM_FPS_PROBE
  xtm_probe_ms_rebuild = XTM_ProbeNowMs() - t_rebuild0;
  xtm_probe_sample_dirty_tip     = XTM_ProbeDirty(NL("tree_geo_tip"), UI_ELEMENT_TYPE_TOOLTIP);
  xtm_probe_sample_dirty_tree    = XTM_ProbeDirty(NL("tree")        , UI_ELEMENT_TYPE_TREE);
  xtm_probe_sample_dirty_console = XTM_ProbeDirty(NL("log_console"), UI_ELEMENT_TYPE_CONSOLE);
  xtm_probe_sample_dirty_brand   = XTM_ProbeDirty(NL("brand_monitor"), UI_ELEMENT_TYPE_IMAGE);
  xtm_probe_sample_dirty_net     = XTM_ProbeDirty(NL("netstatus"), UI_ELEMENT_TYPE_FORM);
  xtm_probe_sample_dirty_total   = XTM_ProbeCountAllDirty(xtm_probe_dirty_names, (int)sizeof(xtm_probe_dirty_names));
  if((xtm_probe_frames_in_phase == 0) && (xtm_probe_warmup_left == 0) &&
     ((xtm_probe_phase == XTM_PROBE_PHASE_IDLE) || (xtm_probe_phase == XTM_PROBE_PHASE_CLEAR_ALL_DIRT)))
    {
      XTM_ProbeLog("%s post-propagate dirty_count=%d names=%s\n", XTM_PROBE_PHASE_NAME[xtm_probe_phase], xtm_probe_sample_dirty_total, xtm_probe_dirty_names);
    }
  const double t_uiupd0 = XTM_ProbeNowMs();
#endif
  if(size_relaid)
    {
      GEN_USERINTERFACE.Elements_SetToRedraw();
      // Page wipe: reseed glass bubbles once (opaque fill + Draw). Not every frame — FPS.
      Toolbar_PreserveBubbles();
      Toolbar_ReseedBubbles();
    }
   else
    {
      // No page wipe: drop stray MustReDraw on toolbar roots so SelectElement / overlap
      // dirt cannot arm a peel. Cheap flag clear only — no Reseed.
      Toolbar_PreserveBubbles();
    }
  GEN_USERINTERFACE.Update();
#if XTM_FPS_PROBE
  xtm_probe_ms_uiupd = XTM_ProbeNowMs() - t_uiupd0;
#endif

#if XTM_FPS_PROBE
  const double t_brand0 = XTM_ProbeNowMs();
  BrandMonitor_RepaintAfterChrome();
  xtm_probe_ms_brand = XTM_ProbeNowMs() - t_brand0;

  const double t_net0 = XTM_ProbeNowMs();
  if(!GEN_USERINTERFACE.Element_IsModalActive())
    {
      InternetStatus_RepaintAfterChrome();
      SatChart_RepaintAfterChrome();
    }
  xtm_probe_ms_net = XTM_ProbeNowMs() - t_net0;
#else
  BrandMonitor_RepaintAfterChrome();
  if(!GEN_USERINTERFACE.Element_IsModalActive())
    {
      InternetStatus_RepaintAfterChrome();
      SatChart_RepaintAfterChrome();
    }
#endif

  {
    UI_LAYOUT* xtm = GEN_USERINTERFACE.Layouts_Get(NL("xtracemonitor"));
    if(xtm && xtm->GetSkin() && xtm->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
      {
        UI_SKINCANVAS* skin = (UI_SKINCANVAS*)xtm->GetSkin();
        if(skin && skin->CompactLegendsNeedRepair())
          skin->RepaintCompactLegendForms(xtm);
      }
  }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Layout_ApplyFlexibleResize(bool compose)
* @brief      Applies the flexible resize layout from the current screen size.
*             Grows/shrinks: valor/footer width, console width+height, tree height (bottom-aligned with
*             console; top fixed with valor), brand_monitor horizontal position. Toolbar and other chrome
*             stay at design geometry. Custom chrome buttons track via UpdateCFGChromesButtonsPosition.
* @param[in]  compose : When true (DrawFrame), wipe background and dirty all elements. When false
*             (CHANGESIZE inside UpdateSize), geometry only _ UpdateSize already PutBackground+Update.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Layout_ApplyFlexibleResize(bool compose)
{
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false;

 
  double W = (double)screen->GetWidth();
  double H = (double)screen->GetHeight();
  if((W < 1.0) || (H < 1.0)) return false;

  UI_LAYOUT* content_layout = GEN_USERINTERFACE.Layouts_Get(NL("xtracemonitor"));
  if(content_layout &&
     ((content_layout->GetDesignWidth() != (XDWORD)W) || (content_layout->GetDesignHeight() != (XDWORD)H)))
    {
      content_layout->SetDesignSize((XDWORD)W, (XDWORD)H);
      if(content_layout->GetStyleSheet())
        {
          content_layout->GetStyleSheet()->SetMediaViewport((int)W, (int)H);
        }
    }

  const double margin    = XTRACEMONITOR_LAYOUT_MARGIN;
  const double gap       = XTRACEMONITOR_LAYOUT_GAP;
  const double panels_x  = XTRACEMONITOR_LAYOUT_PANELS_X;
  const double valor_top = XTRACEMONITOR_LAYOUT_VALOR_TOP;
  const double valor_h   = XTRACEMONITOR_LAYOUT_VALOR_H;
  const double foot_h    = XTRACEMONITOR_LAYOUT_FOOT_H;
  double panel_w = W - margin - panels_x;
  if(panel_w < 1.0) panel_w = 1.0;

  double foot_y  = H - margin;
  double valor_y = valor_top + valor_h;

  if((opstatus_foot_y > 0.0) && (foot_y != opstatus_foot_y) && (opstatus_last_baseline > 0.0))
    {
      opstatus_last_baseline += (foot_y - opstatus_foot_y);
    }

  opstatus_foot_y = foot_y;

  // Tree / treestats stay on the collapsed foot band; console clears the live opstatus height.
  const double tree_w   = XTRACEMONITOR_LAYOUT_PANELS_X - margin - gap; // 210 at design size
  double       tree_bot = foot_y - foot_h - gap;
  double       tree_h   = tree_bot - valor_top;
  if(tree_h < 1.0) tree_h = 1.0;

  gui_tree.ApplyLayoutGeometry(margin, tree_w, tree_h, tree_bot);
  gui_tree.Stats_ApplyGeometry(foot_y, margin, tree_w);
  gui_varstatus.ApplyLayoutGeometry(panel_w, valor_h, valor_y);

  if(opstatus_form && opstatus_form->GetBoundaryLine())
    {
      opstatus_form->GetBoundaryLine()->width = panel_w;
      opstatus_form->GetBoundaryLine()->y     = foot_y;
      opstatus_form->SetIntrinsicWidth(panel_w);
      opstatus_form->SetYPosition(foot_y);

      UI_BOUNDARYLINE* vis = opstatus_form->GetVisibleRect();
      if(vis)
        {
          vis->x     = opstatus_form->GetXPosition();
          vis->y     = foot_y;
          vis->width = panel_w;
        }

      if(opstatus_text && opstatus_text->GetBoundaryLine())
        {
          double text_w = panel_w - (XTRACEMONITOR_LAYOUT_OPSTATUS_TEXT_PAD_X * 2.0);
          if(text_w < 1.0) text_w = 1.0;
          opstatus_text->GetBoundaryLine()->width = text_w;
          opstatus_text->SetIntrinsicWidth(text_w);
        }

      XDWORD visible = 1;
      if(opstatus_expanded && (opstatus_count > 1)) visible = opstatus_count;
      OpStatus_ApplyGeometry(visible);
    }

  // After opstatus height is known: shrink console so expand never overlaps the message frame.
  Layout_ApplyConsoleAboveOpStatus(false);

  layout_applied_w = (int)W;
  layout_applied_h = (int)H;

  if(form_cfg.IsVisible())
    {
      form_cfg.ApplyGeometry();
    }

  if(form_filters.IsVisible())
    {
      form_filters.ApplyGeometry();
    }

  if(form_about.IsVisible())
    {
      form_about.ApplyGeometry();
    }
  if(form_save.IsVisible())
    {
      form_save.ApplyGeometry();
    }
  if(form_dyndns.IsVisible())
    {
      form_dyndns.ApplyGeometry();
    }

  if(!GEN_USERINTERFACE.Element_IsModalActive())
    {
      InternetStatus_ApplyGeometry(W);
      SatChart_ApplyGeometry(W);
    }

  // UpdateSize wipes the canvas and composes from this observer while the border
  // drag blocks the frame loop. An unchanged sparkline box skips ApplyGeometry's
  // paint, so the series would stay blank until the next 1 Hz sample. Redraw the
  // samples already in hand; do not take a new sample.
  if(!compose && !GEN_USERINTERFACE.Element_IsModalActive() && sat_geom_valid)
    {
      sat_dirty = true;
      SatChart_Paint();
    }

  if(!compose) return true;

  GEN_USERINTERFACE.Layout_PutBackground();
  GEN_USERINTERFACE.Elements_SetToRedraw();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Layout_ApplyConsoleAboveOpStatus(bool dirty)
* @brief      Places the console bottom above the live opstatus height (collapsed or expanded).
* @ingroup    UTILITIES
*
* @param[in]  dirty : When true, redraw console (and opstatus) if geometry changed.
*
* @return     bool : true if the console was updated; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Layout_ApplyConsoleAboveOpStatus(bool dirty)
{
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false;

  double W = (double)screen->GetWidth();
  double H = (double)screen->GetHeight();
  if((W < 1.0) || (H < 1.0)) return false;

  const double margin    = XTRACEMONITOR_LAYOUT_MARGIN;
  const double gap       = XTRACEMONITOR_LAYOUT_GAP;
  const double panels_x  = XTRACEMONITOR_LAYOUT_PANELS_X;
  const double valor_top = XTRACEMONITOR_LAYOUT_VALOR_TOP;
  const double valor_h   = XTRACEMONITOR_LAYOUT_VALOR_H;
  const double foot_h    = XTRACEMONITOR_LAYOUT_FOOT_H;

  double panel_w = W - margin - panels_x;
  if(panel_w < 1.0) panel_w = 1.0;

  double foot_y = opstatus_foot_y;
  if(foot_y <= 0.0) foot_y = H - margin;

  double status_h = foot_h;
  if(opstatus_form && opstatus_form->GetBoundaryLine() && (opstatus_form->GetBoundaryLine()->height > 0.0))
    {
      status_h = opstatus_form->GetBoundaryLine()->height;
    }
  if(status_h < foot_h) status_h = foot_h;

  double console_bot = foot_y - status_h - gap;
  double valor_y     = valor_top + valor_h;
  double console_top = valor_y + gap;
  double console_h   = console_bot - console_top;
  if(console_h < 1.0) console_h = 1.0;

  UI_ELEMENT_CONSOLE* console = gui_console.GetElement();

  // Pre-move console top (may be above the layout console_top if valor/resize lagged).
  double old_c_t = console_top;
  if(console && console->GetBoundaryLine() && (console->GetBoundaryLine()->height > 0.0))
    {
      old_c_t = UI_BOUNDARYLINE_EdgeTop(console->GetYPosition(), console->GetBoundaryLine()->height);
    }

  bool changed = true;
  if(console && console->GetBoundaryLine())
    {
      changed = (console->GetBoundaryLine()->width  != panel_w)    ||
                (console->GetBoundaryLine()->height != console_h)  ||
                (console->GetBoundaryLine()->y      != console_bot);
    }

  if(!gui_console.ApplyLayoutGeometry(panel_w, console_h, console_bot)) return false;

  if(dirty && changed)
    {
      UI_LAYOUT* layout = NULL;
      if(console) layout = console->GetLayout();
      if(!layout && opstatus_form) layout = opstatus_form->GetLayout();

      if(layout && layout->GetSkin() && (layout->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS))
        {
          UI_SKINCANVAS* skin   = (UI_SKINCANVAS*)layout->GetSkin();
          GRP2DCANVAS*   canvas = skin->GetCanvas();
          if(canvas)
            {
              // Wipe the whole console column from the highest console top down to the foot:
              // covers shrink gap, old borders, and opstatus glyphs left after expand/collapse.
              const double pad = 3.0;
              double wipe_l = panels_x - pad;
              double wipe_r = panels_x + panel_w + pad;
              double wipe_t = ((old_c_t < console_top) ? old_c_t : console_top) - pad;
              double wipe_b = foot_y + pad;

              XBYTE pr = 24, pg = 28, pb = 36, pa = 255;
              if(layout->GetBackground() && layout->GetBackground()->GetColor() &&
                 layout->GetBackground()->GetColor()->IsValid())
                {
                  UI_COLOR* page = layout->GetBackground()->GetColor();
                  pr = (XBYTE)page->GetRed();
                  pg = (XBYTE)page->GetGreen();
                  pb = (XBYTE)page->GetBlue();
                  pa = (XBYTE)page->GetAlpha();
                }

              GRP2DCOLOR_RGBA8 fill(pr, pg, pb, pa);
              GRP2DCOLOR_RGBA8 noline(0, 0, 0, 0);
              canvas->SetFillColor(&fill);
              canvas->SetLineColor(&noline);
              canvas->SetLineWidth(1.0f);
              if(wipe_b > wipe_t) canvas->Rectangle(wipe_l, wipe_b, wipe_r, wipe_t, true);

              // Drop stale rebuild snapshots without restoring (page wipe already cleaned the band).
              auto drop_area = [&](UI_ELEMENT* el)
                {
                  if(!el) return;
                  GRP2DREBUILDAREA* area = skin->GetRebuildAreaByElement(el);
                  if(!area) return;
                  XVECTOR<GRP2DREBUILDAREA*>* areas = skin->GetRebuildAreas();
                  if(areas) areas->Delete(area);
                  GEN_DELETE area;
                };
              drop_area(console);
              drop_area(gui_console.GetTrackButton());
              drop_area(opstatus_form);
              if(opstatus_text) skin->DiscardTextBackdrop(opstatus_text);
              // Collapse path: expanded FormBackdrop is taller than the new foot. Draw_Form's
              // mismatch branch PutBitmapNoAlpha's that tall cache AFTER console redraw and
              // blanks the restored log until the next console line. Drop without restoring.
              if(opstatus_form) skin->DiscardFormBackdrop(opstatus_form);
            }
        }

      gui_console.SetToRedraw();
      if(opstatus_form) GEN_USERINTERFACE.Elements_SetToRedraw(opstatus_form, true);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::BrandMonitor_Resolve()
* @brief      Resolves the layout brand_monitor image element pointer.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::BrandMonitor_Resolve()
{
  brand_monitor = (UI_ELEMENT_IMAGE*)GEN_USERINTERFACE.Element_Get(NL("brand_monitor"), UI_ELEMENT_TYPE_IMAGE);
  // Optional art (removed from main layout); soft-fail so Ini continues.
  if(!brand_monitor) return true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::BrandMonitor_RepaintAfterChrome()
* @brief      Re-blits brand_monitor while a repair window is armed, so caption rebuild cannot crop its top.
* @ingroup    UTILITIES
*
* @return     bool : true if the brand was repainted; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::BrandMonitor_RepaintAfterChrome()
{
  // Idle every-frame page wipe + image blit. Same class of cost as the netstatus
  // wipe that dropped ~60 to ~48 FPS. Caption rebuild only stamps this AABB on
  // resize, theme, language and chrome refresh, which arm brand_repair_frames.
  if(brand_repair_frames <= 0) return false;
  brand_repair_frames--;

  if(!brand_monitor || !brand_monitor->IsVisible() || !brand_monitor->GetBoundaryLine()) return false;

  UI_LAYOUT* layout = brand_monitor->GetLayout();
  if(!layout || !layout->GetSkin()) return false;
  if(layout->GetSkin()->GetDrawMode() != UI_SKIN_DRAWMODE_CANVAS) return false;

  UI_SKINCANVAS* skin_canvas = (UI_SKINCANVAS*)layout->GetSkin();
  GRP2DCANVAS*   canvas      = skin_canvas->GetCanvas();
  if(!canvas) return false;

  double x = brand_monitor->GetXPosition();
  double y = brand_monitor->GetYPosition();
  double w = brand_monitor->GetBoundaryLine()->width;
  double h = brand_monitor->GetBoundaryLine()->height;
  if((w < 1.0) || (h < 1.0)) return false;

  double left   = UI_BOUNDARYLINE_EdgeLeft(x, w);
  double top    = UI_BOUNDARYLINE_EdgeTop (y, h);
  double bottom = top + h;
  const double valor_top = XTRACEMONITOR_LAYOUT_VALOR_TOP;
  if(bottom > valor_top) bottom = valor_top;
  if(bottom <= top) return false;

  XBYTE pr = 24, pg = 28, pb = 36;
  if(layout->GetBackground() && layout->GetBackground()->GetColor() &&
     layout->GetBackground()->GetColor()->IsValid())
    {
      UI_COLOR* page = layout->GetBackground()->GetColor();
      pr = (XBYTE)page->GetRed();
      pg = (XBYTE)page->GetGreen();
      pb = (XBYTE)page->GetBlue();
    }

  GRP2DCOLOR_RGBA8 pagecol(pr, pg, pb, 255);
  GRP2DCOLOR_RGBA8 noline(0, 0, 0, 0);

  canvas->SetFillColor(&pagecol);
  canvas->SetLineColor(&noline);
  canvas->SetLineWidth(1.0f);
  canvas->Rectangle(left, bottom, left + w, top, true);

  brand_monitor->SetMustReDraw(true);
  return skin_canvas->Draw(brand_monitor);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::InternetStatus_Resolve()
* @brief      Resolves the top-right net-status LED and text elements.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::InternetStatus_Resolve()
{
  netstatus_form  = (UI_ELEMENT_FORM*)GEN_USERINTERFACE.Element_Get(NL("netstatus")      , UI_ELEMENT_TYPE_FORM);
  netstatus_led   = (UI_ELEMENT_FORM*)GEN_USERINTERFACE.Element_Get(NL("netstatus_led")  , UI_ELEMENT_TYPE_FORM);
  netstatus_state = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("netstatus_state"), UI_ELEMENT_TYPE_TEXT);
  netstatus_ip    = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("netstatus_ip")   , UI_ELEMENT_TYPE_TEXT);
  netstatus_udp   = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("netstatus_udp")  , UI_ELEMENT_TYPE_TEXT);

  if(!netstatus_form || !netstatus_led || !netstatus_state || !netstatus_ip || !netstatus_udp) return false;

  // Compact fixed box _ never show scroll chrome even if form default overflow is AUTO.
  netstatus_form->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_ALL, UI_OVERFLOW_HIDDEN);
  netstatus_form->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  netstatus_form->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);
  netstatus_form->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  netstatus_form->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);
  netstatus_form->Scroll_SetVisible(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  netstatus_form->Scroll_SetVisible(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);

  // Same chrome as valor/console/tree (XML: roundrect 4, frame_line, console_back).
  netstatus_form->SetRoundRect(4);
  netstatus_form->SetBorderWidth(1.0);
  if(netstatus_form->GetBorderColor())
    {
      netstatus_form->SetBorderColorFromString(NL("70,80,95,255"));
    }
  if(netstatus_form->GetBackgroundColor())
    {
      netstatus_form->GetBackgroundColor()->SetFromString(NL("12,14,18,255"));
      netstatus_form->SetBackgroundColorSet(true);
    }

  // Opaque console_back plate under each line: Draw_Text self-clears glyphs; matches the frame fill.
  auto set_ink_and_plate = [](UI_ELEMENT_TEXT* el)
    {
      if(!el) return;
      if(el->GetColor())
        {
          el->GetColor()->SetRed(220);
          el->GetColor()->SetGreen(226);
          el->GetColor()->SetBlue(235);
          el->GetColor()->SetAlpha(255);
          el->GetColor()->SetValid(true);
        }
      if(el->GetBackgroundColor())
        {
          el->GetBackgroundColor()->SetRed(12);
          el->GetBackgroundColor()->SetGreen(14);
          el->GetBackgroundColor()->SetBlue(18);
          el->GetBackgroundColor()->SetAlpha(255);
          el->GetBackgroundColor()->SetValid(true);
          el->SetBackgroundColorSet(true);
        }
    };
  set_ink_and_plate(netstatus_state);
  set_ink_and_plate(netstatus_ip);
  set_ink_and_plate(netstatus_udp);

  // Opaque LED fill from the start _ tiny forms without fill are page-wiped as "legend strips".
  if(netstatus_led->GetBackgroundColor())
    {
      netstatus_led->GetBackgroundColor()->SetRed(120);
      netstatus_led->GetBackgroundColor()->SetGreen(130);
      netstatus_led->GetBackgroundColor()->SetBlue(140);
      netstatus_led->GetBackgroundColor()->SetAlpha(255);
      netstatus_led->GetBackgroundColor()->SetValid(true);
      netstatus_led->SetBackgroundColorSet(true);
    }
  netstatus_led->SetVisible(true);
  netstatus_prev_valid = false;
  netstatus_ghost_frames = 0;

  if(netstatus_timer) netstatus_timer->Reset();

  #ifdef APPFLOW_EXTENDED_INTERNETSTATUS_ACTIVE
  // GEN already polls connection / public IP on APPFLOW_EXTENDED's background path _
  // tighten cadence a bit so the LED tracks sooner than the default 30s / 3600s.
  {
    APPFLOWEXTENDED_INTERNETSTATUS* inet = APPFLOW_EXTENDED.GetInternetStatus();
    APPFLOWINTERNETSERVICES*        svc  = inet ? inet->GetInternetServices() : NULL;
    if(svc)
      {
        svc->ChangeCadenceCheck(APPFLOWINTERNETSERVICES_TASKID_CHECKCONNECTIONINTERNET, 5, true);
        svc->ChangeCadenceCheck(APPFLOWINTERNETSERVICES_TASKID_GETIPS, 30, true);
      }
  }
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::InternetStatus_WipeCluster(double left, double top, double right, double bottom)
* @brief      Opaque page wipe over a netstatus AABB (repair / language-shrink path).
* @ingroup    UTILITIES
*
* @param[in]  left : Left edge of the wipe rectangle.
* @param[in]  top : Top edge of the wipe rectangle.
* @param[in]  right : Right edge of the wipe rectangle.
* @param[in]  bottom : Bottom edge of the wipe rectangle.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::InternetStatus_WipeCluster(double left, double top, double right, double bottom)
{
  if((right <= left) || (bottom <= top)) return false;

  UI_LAYOUT* layout = netstatus_state ? netstatus_state->GetLayout() : NULL;
  if(!layout || !layout->GetSkin() || layout->GetSkin()->GetDrawMode() != UI_SKIN_DRAWMODE_CANVAS) return false;

  UI_SKINCANVAS* skin   = (UI_SKINCANVAS*)layout->GetSkin();
  GRP2DCANVAS*   canvas = skin->GetCanvas();
  if(!canvas) return false;

  XBYTE pr = 24, pg = 28, pb = 36;
  if(layout->GetBackground() && layout->GetBackground()->GetColor() &&
     layout->GetBackground()->GetColor()->IsValid())
    {
      UI_COLOR* page = layout->GetBackground()->GetColor();
      pr = (XBYTE)page->GetRed();
      pg = (XBYTE)page->GetGreen();
      pb = (XBYTE)page->GetBlue();
    }

  // Opaque page wipe for netstatus repair frames only (not every idle DrawFrame).
  // Prefer AGG Rectangle: PutPixel over the ~280x70 cluster alone was tens of thousands
  // of copy_pixel calls per invocation.
  GRP2DCOLOR_RGBA8 pagecol(pr, pg, pb, 255);
  GRP2DCOLOR_RGBA8 noline(0, 0, 0, 0);
  canvas->SetFillColor(&pagecol);
  canvas->SetLineColor(&noline);
  canvas->SetLineWidth(1.0f);
  canvas->Rectangle(left, bottom, right, top, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::InternetStatus_PaintCluster()
* @brief      Redraws the netstatus frame, LED and text lines after a page wipe.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::InternetStatus_PaintCluster()
{
  if(!netstatus_led || !netstatus_state || !netstatus_ip || !netstatus_udp) return false;

  UI_LAYOUT* layout = netstatus_state->GetLayout();
  if(!layout || !layout->GetSkin() || layout->GetSkin()->GetDrawMode() != UI_SKIN_DRAWMODE_CANVAS) return false;

  UI_SKINCANVAS* skin = (UI_SKINCANVAS*)layout->GetSkin();

  // After an opaque page wipe, drop TextBackdrop WITHOUT restore so Draw_Text does not
  // PutBitmapNoAlpha a stale (glyph-baked) snapshot over the clean page, then re-captures.
  skin->DiscardTextBackdrop(netstatus_state);
  skin->DiscardTextBackdrop(netstatus_ip);
  skin->DiscardTextBackdrop(netstatus_udp);

  if(netstatus_form) netstatus_form->SetMustReDraw(true);
  netstatus_led->SetMustReDraw(true);
  netstatus_state->SetMustReDraw(true);
  netstatus_ip->SetMustReDraw(true);
  netstatus_udp->SetMustReDraw(true);

  // Frame first (same Draw_Form chrome as valor), then LED + lines on top.
  if(netstatus_form) skin->Draw(netstatus_form);
  skin->Draw(netstatus_led);
  skin->Draw(netstatus_state);
  skin->Draw(netstatus_ip);
  skin->Draw(netstatus_udp);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::InternetStatus_RepaintAfterChrome()
* @brief      Ghost/resize repair: wipe union AABB then paint the netstatus cluster.
* @ingroup    UTILITIES
*
* @return     bool : true if a repair wipe was applied; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::InternetStatus_RepaintAfterChrome()
{
  if(!netstatus_led || !netstatus_state || !netstatus_ip || !netstatus_udp) return false;
  if(!netstatus_prev_valid) return false;
  if(GEN_USERINTERFACE.Element_IsModalActive()) return false;

  // Idle every-frame wipe+PaintCluster (AGG rect + form/LED + 3 text redraws) dropped FPS
  // from ~60 to ~48. Only repair while the ES→EN ghost union is live, or a short
  // post-resize / theme window is armed (chrome caption rebuild can stamp this AABB).
  if((netstatus_ghost_frames <= 0) && (netstatus_repair_frames <= 0))
    return false;

  double wipe_l = netstatus_prev_l;
  double wipe_t = netstatus_prev_t;
  double wipe_r = netstatus_prev_r;
  double wipe_b = netstatus_prev_b;
  if(netstatus_ghost_frames > 0)
    {
      if(netstatus_ghost_l < wipe_l) wipe_l = netstatus_ghost_l;
      if(netstatus_ghost_t < wipe_t) wipe_t = netstatus_ghost_t;
      if(netstatus_ghost_r > wipe_r) wipe_r = netstatus_ghost_r;
      if(netstatus_ghost_b > wipe_b) wipe_b = netstatus_ghost_b;
      netstatus_ghost_frames--;
    }
  if(netstatus_repair_frames > 0) netstatus_repair_frames--;

  if(!InternetStatus_WipeCluster(wipe_l, wipe_t, wipe_r, wipe_b))
    return false;
  return InternetStatus_PaintCluster();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::SatChart_ApplyGeometry(double canvas_w)
* @brief      Places the saturation sparkline to the right of the toolbar bubbles
*             (2× the inter-bubble gap), same vertical band as the 72px icons.
*             An unchanged box is a no-op (no wipe, no paint).
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::SatChart_ApplyGeometry(double canvas_w)
{
  if(canvas_w < 32.0) return false;

  // Last toolbar bubble is Exit (after Config); sparkline sits in the gap to netstatus.
  UI_ELEMENT* last_btn = GEN_USERINTERFACE.Element_Get(NL("exit-btn"), UI_ELEMENT_TYPE_MULTIOPTION);
  UI_ELEMENT* last_lbl = GEN_USERINTERFACE.Element_Get(NL("exit-lbl"), UI_ELEMENT_TYPE_FORM);
  if(!last_btn || !last_btn->GetBoundaryLine())
    {
      last_btn = GEN_USERINTERFACE.Element_Get(NL("config-btn"), UI_ELEMENT_TYPE_MULTIOPTION);
      last_lbl = GEN_USERINTERFACE.Element_Get(NL("config-lbl"), UI_ELEMENT_TYPE_FORM);
    }
  if(!last_btn || !last_btn->GetBoundaryLine()) return false;

  const double btn_x = last_btn->GetXPosition();
  const double btn_w = last_btn->GetBoundaryLine()->width;
  const double btn_y = last_btn->GetYPosition();   // bubble bottom
  const double btn_h = last_btn->GetBoundaryLine()->height;

  double bubbles_right = UI_BOUNDARYLINE_EdgeRight(btn_x, btn_w);
  // Height = bubble + legend text under it (same band as toolbar icons + captions).
  double band_top    = UI_BOUNDARYLINE_EdgeTop(btn_y, btn_h);
  double band_bottom = btn_y;
  if(last_lbl && last_lbl->GetBoundaryLine())
    {
      const double lbl_x = last_lbl->GetXPosition();
      const double lbl_w = last_lbl->GetBoundaryLine()->width;
      const double lbl_y = last_lbl->GetYPosition();
      const double lbl_h = last_lbl->GetBoundaryLine()->height;
      const double lbl_r = UI_BOUNDARYLINE_EdgeRight(lbl_x, lbl_w);
      const double lbl_t = UI_BOUNDARYLINE_EdgeTop(lbl_y, lbl_h);
      if(lbl_r > bubbles_right) bubbles_right = lbl_r;
      if(lbl_y > band_bottom) band_bottom = lbl_y;
      if(lbl_t < band_top)    band_top    = lbl_t;
    }

  const double top    = band_top;
  const double bottom = band_bottom;

  // Horizontal: X = center between last bubble(+legend) and the visible netstatus frame
  // as they sit at minimum window width. Derived from frame_w (not wipe AABB / current
  // canvas), so it stays put when the window grows and recenters if the frame remasures.
  if(!netstatus_form || !netstatus_form->GetBoundaryLine()) return false;

  const double frame_w = netstatus_form->GetBoundaryLine()->width;
  if(frame_w < 8.0) return false;

  const double min_w           = (double)XTRACEMONITOR_WINDOW_WIDTH;
  const double net_left_at_min = min_w - XTRACEMONITOR_LAYOUT_MARGIN - frame_w;

  const double space_l = bubbles_right;
  const double space_r = net_left_at_min;
  const double space_w = space_r - space_l;
  if(space_w < XTRACEMONITOR_SAT_CHART_MIN_W) return false;

  double width = XTRACEMONITOR_SAT_CHART_W;
  if(width > space_w) width = space_w;
  if(width < XTRACEMONITOR_SAT_CHART_MIN_W) width = XTRACEMONITOR_SAT_CHART_MIN_W;
  if(width > space_w) return false;

  const double left = space_l + (space_w - width) * 0.5;

  const double new_l = left;
  const double new_t = top;
  const double new_r = left + width;
  const double new_b = bottom;

  auto almost_eq = [](double a, double b) -> bool
    {
      double d = a - b;
      if(d < 0.0) d = -d;
      return d < 0.5;
    };

  // InternetStatus_Update calls this on every latency/IP poll. Same box must not
  // wipe and paint the sparkline again (SatChart_Update already painted this tick).
  if(sat_geom_valid &&
     almost_eq(sat_l, new_l) && almost_eq(sat_t, new_t) &&
     almost_eq(sat_r, new_r) && almost_eq(sat_b, new_b))
    {
      return true;
    }

  const double prev_l = sat_l;
  const double prev_t = sat_t;
  const double prev_r = sat_r;
  const double prev_b = sat_b;
  const bool   had    = sat_geom_valid;

  sat_l = new_l;
  sat_t = new_t;
  sat_r = new_r;
  sat_b = new_b;
  sat_geom_valid = true;
  sat_dirty = true;
  if(sat_repair_frames < 3) sat_repair_frames = 3;

  if(had)
    {
      double wipe_l = (prev_l < sat_l) ? prev_l : sat_l;
      double wipe_t = (prev_t < sat_t) ? prev_t : sat_t;
      double wipe_r = (prev_r > sat_r) ? prev_r : sat_r;
      double wipe_b = (prev_b > sat_b) ? prev_b : sat_b;
      InternetStatus_WipeCluster(wipe_l - 2.0, wipe_t - 2.0, wipe_r + 2.0, wipe_b + 2.0);
    }

  return SatChart_Paint();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::SatChart_Sample()
* @brief      Appends one 1 Hz saturation sample from GEN queue counters.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::SatChart_Sample()
{
  const XDWORD pushed  = traceserver.GetPushedCount();
  const XDWORD fed     = traceserver.GetFedCount();
  const XDWORD dropped = traceserver.GetDroppedCount();
  const XDWORD queued  = traceserver.GetQueuedCount();
  const XDWORD maxq    = traceserver.GetMaxMessages();

  XTRACEMONITOR_SAT_SAMPLE sample;
  sample.in_rate   = 0.0f;
  sample.fed_rate  = 0.0f;
  sample.drop_rate = 0.0f;
  sample.queue_pct = (maxq > 0) ? ((float)queued / (float)maxq) : 0.0f;
  if(sample.queue_pct < 0.0f) sample.queue_pct = 0.0f;
  if(sample.queue_pct > 1.0f) sample.queue_pct = 1.0f;

  if(sat_have_prev)
    {
      sample.in_rate   = (float)(pushed  - sat_prev_pushed);
      sample.fed_rate  = (float)(fed     - sat_prev_fed);
      sample.drop_rate = (float)(dropped - sat_prev_dropped);
      if(sample.in_rate   < 0.0f) sample.in_rate   = 0.0f;
      if(sample.fed_rate  < 0.0f) sample.fed_rate  = 0.0f;
      if(sample.drop_rate < 0.0f) sample.drop_rate = 0.0f;
    }

  sat_prev_pushed  = pushed;
  sat_prev_fed     = fed;
  sat_prev_dropped = dropped;
  sat_have_prev    = true;

  sat_samples[sat_head] = sample;
  sat_head = (sat_head + 1) % XTRACEMONITOR_SAT_HISTORY_MAX;
  if(sat_count < (XDWORD)XTRACEMONITOR_SAT_HISTORY_MAX) sat_count++;

  sat_last_in        = sample.in_rate;
  sat_last_fed       = sample.fed_rate;
  sat_last_drop      = sample.drop_rate;
  sat_last_queue_pct = sample.queue_pct;
  sat_dirty          = true;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::SatChart_Paint()
* @brief      Lightweight canvas sparkline (in/out rates + queue fill + drop). Avoids
*             UI statisticschart SVG rebuild, which collapsed XTM frame rate.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::SatChart_Paint()
{
  if(!sat_geom_valid || !sat_dirty) return sat_geom_valid;

  UI_LAYOUT* layout = GEN_USERINTERFACE.Layouts_Get(NL("xtracemonitor"));
  if(!layout || !layout->GetSkin() || layout->GetSkin()->GetDrawMode() != UI_SKIN_DRAWMODE_CANVAS) return false;

  UI_SKINCANVAS* skin   = (UI_SKINCANVAS*)layout->GetSkin();
  GRP2DCANVAS*   canvas = skin ? skin->GetCanvas() : NULL;
  if(!canvas) return false;

  XTRACEMONITOR_CFG& cfg = XTRACEMONITOR_CFG::GetInstance(false);
  const bool light = (cfg.ResolveColorTheme(cfg.GetColorTheme()) == XTRACEMONITOR_CFG_COLORTHEME_LIGHT);

  const double pad  = XTRACEMONITOR_SAT_CHART_PAD;
  const double left = sat_l;
  const double top  = sat_t;
  const double right  = sat_r;
  const double bottom = sat_b;
  const XDWORD text_sf = (XDWORD)XTRACEMONITOR_SAT_CHART_TEXT_SIZE;

  // Transparent plate: wipe with page color (no filled frame).
  InternetStatus_WipeCluster(left - 1.0, top - 1.0, right + 1.0, bottom + 1.0);

  // Text OUTSIDE the plot: top-right, 4px from widget edges; +6px extra gap above the plot top axis.
  // Layout: [sat_t + 4][text][4+6 px][plot_t ... plot_b][pad][sat_b]
  const double text_gap_extra = 6.0;
  const double text_baseline  = top + pad + (double)text_sf;
  const double plot_t = text_baseline + pad + text_gap_extra;  // top axis — text stays above this
  const double plot_l = left + pad;
  const double plot_r = right - pad;
  const double plot_b = bottom - pad;
  const double plot_w = plot_r - plot_l;
  const double plot_h = plot_b - plot_t;
  if((plot_w < 8.0) || (plot_h < 8.0))
    {
      sat_dirty = false;
      return true;
    }

  XSTRING iotxt;
  iotxt.Format(NL("in %.0f / out %.0f"), (double)sat_last_in, (double)sat_last_fed);
  GRP2DCOLOR_RGBA8 ink(light ? 40 : 220, light ? 44 : 226, light ? 52 : 235, 255);
  if(canvas->Vectorfont_GetConfig())
    {
      canvas->Vectorfont_GetConfig()->SetColor(&ink);
      canvas->Vectorfont_GetConfig()->SetSize((double)text_sf);
    }
  double tw = skin->GetWidthString(iotxt.Get(), text_sf);
  if(tw < 1.0) tw = (double)iotxt.GetSize() * (double)text_sf * 0.55;
  double tx = right - pad - tw;
  if(tx < left + pad) tx = left + pad;
  // Never let the baseline reach/pass the plot top axis.
  double ty = text_baseline;
  if(ty > (plot_t - 1.0)) ty = plot_t - 1.0;
  canvas->VectorFont_Printf(tx, ty, NL("%s"), iotxt.Get());

  // Axis ink: white on dark theme, black on light.
  GRP2DCOLOR_RGBA8 axis(light ? 0 : 255, light ? 0 : 255, light ? 0 : 255, 220);
  GRP2DCOLOR_RGBA8 noline(0, 0, 0, 0);
  canvas->SetLineColor(&axis);
  canvas->SetLineWidth(1.0f);
  canvas->SetFillColor(&noline);
  canvas->Line(plot_l, plot_b, plot_r, plot_b);   // X
  canvas->Line(plot_l, plot_b, plot_l, plot_t);   // Y

  if(sat_count < 1)
    {
      sat_dirty = false;
      return true;
    }

  // 1 sample = 1 px. Fills left→right; when full, newest stays at the right and
  // oldest scroll off the left (no horizontal stretch/compress).
  const XDWORD cols = (XDWORD)plot_w;
  if(cols < 2)
    {
      sat_dirty = false;
      return true;
    }

  const XDWORD n = (sat_count < cols) ? sat_count : cols;
  float peak = 0.0f;
  for(XDWORD i = 0; i < n; i++)
    {
      const XDWORD idx = (sat_head + XTRACEMONITOR_SAT_HISTORY_MAX - n + i) % XTRACEMONITOR_SAT_HISTORY_MAX;
      const XTRACEMONITOR_SAT_SAMPLE& s = sat_samples[idx];
      if(s.in_rate  > peak) peak = s.in_rate;
      if(s.fed_rate > peak) peak = s.fed_rate;
    }
  // Scale floor so a flat zero trace still has a vertical range. The label shows the real peak.
  float ymax = (peak > 1.0f) ? peak : 1.0f;

  // Y-axis maximum of the visible segment. Literal prefix, same baseline as "in / out".
  XSTRING maxtxt;
  maxtxt.Format(NL("max. in %.0f"), (double)peak);
  if(canvas->Vectorfont_GetConfig())
    {
      canvas->Vectorfont_GetConfig()->SetColor(&ink);
      canvas->Vectorfont_GetConfig()->SetSize((double)text_sf);
    }
  canvas->VectorFont_Printf(plot_l, ty, NL("%s"), maxtxt.Get());

  if(n < 2)
    {
      sat_dirty = false;
      return true;
    }

  auto sample_at = [&](XDWORD i) -> const XTRACEMONITOR_SAT_SAMPLE&
    {
      const XDWORD idx = (sat_head + XTRACEMONITOR_SAT_HISTORY_MAX - n + i) % XTRACEMONITOR_SAT_HISTORY_MAX;
      return sat_samples[idx];
    };

  auto draw_rate = [&](int which, const GRP2DCOLOR_RGBA8& color)
    {
      canvas->SetLineColor(&color);
      canvas->SetLineWidth(1.2f);
      bool have = false;
      double prev_x = 0.0;
      double prev_y = 0.0;
      for(XDWORD i = 0; i < n; i++)
        {
          const XTRACEMONITOR_SAT_SAMPLE& s = sample_at(i);
          const float v = (which == 0) ? s.in_rate : s.fed_rate;
          const double x = plot_l + (double)i;
          double y = plot_b - (((double)v / (double)ymax) * plot_h);
          if(y < plot_t) y = plot_t;
          if(y > plot_b) y = plot_b;
          if(have) canvas->Line(prev_x, prev_y, x, y);
          prev_x = x;
          prev_y = y;
          have = true;
        }
    };

  GRP2DCOLOR_RGBA8 col_in (80, 180, 255, 255);
  GRP2DCOLOR_RGBA8 col_fed(80, 200, 120, 255);
  draw_rate(0, col_in);
  draw_rate(1, col_fed);

  // Redraw axes on top so series never hide them.
  canvas->SetLineColor(&axis);
  canvas->SetLineWidth(1.0f);
  canvas->Line(plot_l, plot_b, plot_r, plot_b);
  canvas->Line(plot_l, plot_b, plot_l, plot_t);

  sat_dirty = false;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::SatChart_Update(bool force)
* @brief      1 Hz sampler + canvas sparkline paint.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::SatChart_Update(bool force)
{
  if(!force && netstatus_timer &&
     (netstatus_timer->GetMeasureMilliSeconds() < (XDWORD)XTRACEMONITOR_NETSTATUS_POLL_MS))
    {
      return true;
    }

  SatChart_Sample();

  // Own the 1 Hz tick while a modal suppresses InternetStatus_Update.
  if(GEN_USERINTERFACE.Element_IsModalActive() && netstatus_timer)
    netstatus_timer->Reset();

  if(!sat_geom_valid && GetMainScreen())
    {
      SatChart_ApplyGeometry((double)GetMainScreen()->GetWidth());
    }

  return SatChart_Paint();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::SatChart_RepaintAfterChrome()
* @brief      Repaints the sparkline while its own repair window is armed.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::SatChart_RepaintAfterChrome()
{
  if(!sat_geom_valid) return false;

  // Netstatus ghost/repair must not drag the chart. Only a chart move, resize,
  // theme, language, or a netstatus wipe that actually covers this box arms it.
  if(sat_repair_frames > 0)
    {
      sat_repair_frames--;
      sat_dirty = true;
    }
   else if(!sat_dirty)
    {
      return false;
    }

  return SatChart_Paint();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::InternetStatus_DropStaleCaches()
* @brief      Drop netstatus rebuild/TextBackdrop caches without restoring (language shrink path).
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::InternetStatus_DropStaleCaches()
{
  if(!netstatus_state) return false;

  UI_LAYOUT* layout = netstatus_state->GetLayout();
  if(!layout || !layout->GetSkin() || layout->GetSkin()->GetDrawMode() != UI_SKIN_DRAWMODE_CANVAS) return false;

  UI_SKINCANVAS* skin = (UI_SKINCANVAS*)layout->GetSkin();

  // PreDraw keeps an existing rebuild area even after the element moves/shrinks. Language change
  // then dirties the layout and RebuildAllAreas PutBitmapNoAlpha's the OLD Spanish left-border
  // column back onto the page. Drop those areas without restore while geometry is still old.
  UI_ELEMENT* els[] = { (UI_ELEMENT*)netstatus_form, (UI_ELEMENT*)netstatus_led,
                        (UI_ELEMENT*)netstatus_state, (UI_ELEMENT*)netstatus_ip, (UI_ELEMENT*)netstatus_udp };
  for(XDWORD i = 0; i < (XDWORD)(sizeof(els) / sizeof(els[0])); i++)
    {
      if(!els[i]) continue;
      skin->EraseElementRebuildArea(els[i]);
    }

  skin->DiscardTextBackdrop(netstatus_state);
  skin->DiscardTextBackdrop(netstatus_ip);
  skin->DiscardTextBackdrop(netstatus_udp);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::InternetStatus_ApplyGeometry(double canvas_w)
* @brief      Right-aligns the net-status cluster under the caption on the live canvas width.
* @ingroup    UTILITIES
*
* @param[in]  canvas_w : Live canvas width in pixels.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::InternetStatus_ApplyGeometry(double canvas_w)
{
  if(!netstatus_led || !netstatus_state || !netstatus_ip || !netstatus_udp) return false;
  if(!netstatus_led->GetBoundaryLine() || !netstatus_state->GetBoundaryLine() ||
     !netstatus_ip->GetBoundaryLine() || !netstatus_udp->GetBoundaryLine()) return false;

  // Frame right edge = valor/console right edge (canvas_w - LAYOUT_MARGIN).
  const double margin    = XTRACEMONITOR_LAYOUT_MARGIN;
  const double led       = XTRACEMONITOR_LAYOUT_NETSTATUS_LED;
  const double line_h    = XTRACEMONITOR_LAYOUT_NETSTATUS_LINE_H;
  const double line_gap  = XTRACEMONITOR_LAYOUT_NETSTATUS_LINE_GAP;
  const double led_gap   = XTRACEMONITOR_LAYOUT_NETSTATUS_LED_GAP;
  const double text_pad  = XTRACEMONITOR_LAYOUT_NETSTATUS_TEXT_PAD;
  const double frame_pad = XTRACEMONITOR_LAYOUT_NETSTATUS_FRAME_PAD;

  UI_SKINCANVAS* skin = NULL;
  UI_LAYOUT* layout = netstatus_state->GetLayout();
  if(layout && layout->GetSkin() && layout->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
    {
      skin = (UI_SKINCANVAS*)layout->GetSkin();
    }

  auto measure = [&](UI_ELEMENT_TEXT* el) -> double
    {
      if(!el || !el->GetText() || el->GetText()->IsEmpty()) return 120.0;
      XDWORD sf = el->GetSizeFont();
      if(sf < 1) sf = 12;
      if(!skin) return (double)el->GetText()->GetSize() * (double)sf * 0.55;
      double tw = skin->GetWidthString(el->GetText()->Get(), sf);
      if(tw < 1.0) tw = 120.0;
      return tw;
    };

  double tw_state = measure(netstatus_state);
  double tw_ip    = measure(netstatus_ip);
  double tw_udp   = measure(netstatus_udp);
  double text_w   = tw_state;
  if(tw_ip  > text_w) text_w = tw_ip;
  if(tw_udp > text_w) text_w = tw_udp;
  text_w += text_pad;

  const double content_w = led + led_gap + text_w;
  const double content_h = (line_h * 3.0) + (line_gap * 2.0);
  const double frame_w   = content_w + (frame_pad * 2.0);
  const double frame_h   = content_h + (frame_pad * 2.0);

  double frame_right = canvas_w - margin;
  if(frame_right < margin + frame_w) frame_right = margin + frame_w;
  const double frame_x = frame_right - frame_w;

  // Same vertical gap as valor_console (LAYOUT_GAP): frame bottom sits GAP above valor top.
  const double gap          = XTRACEMONITOR_LAYOUT_GAP;
  const double frame_bottom = XTRACEMONITOR_LAYOUT_VALOR_TOP - gap;
  const double frame_top    = frame_bottom - frame_h;
  const double content_top  = frame_top + frame_pad;
  const double state_y      = content_top + line_h;
  const double ip_y         = state_y + line_h + line_gap;
  const double udp_y        = ip_y + line_h + line_gap;
  const double led_y        = state_y - ((line_h - led) * 0.5);

  const double led_x  = frame_x + frame_pad;
  const double text_x = led_x + led + led_gap;

  // Wipe union of previous+new AABB. Language shrink (ES→EN) leaves the old left border /
  // glyph overhang outside the new frame; pad must cover border AA + FreeType side bearings.
  const double pad = 6.0;
  const double cluster_l = frame_x - pad;
  const double cluster_t = frame_top - pad;
  const double cluster_r = frame_right + pad;
  const double cluster_b = frame_bottom + pad;

  auto almost_eq = [](double a, double b) -> bool
    {
      double d = a - b;
      if(d < 0.0) d = -d;
      return d < 0.5;
    };

  // Latency-only polls often keep the same AABB (same digit count). Skip DropStaleCaches /
  // wipe / repair arm — still PaintCluster for the new glyphs.
  bool geom_changed = !netstatus_prev_valid;
  if(netstatus_prev_valid)
    {
      if(!almost_eq(netstatus_prev_l, cluster_l) ||
         !almost_eq(netstatus_prev_t, cluster_t) ||
         !almost_eq(netstatus_prev_r, cluster_r) ||
         !almost_eq(netstatus_prev_b, cluster_b))
        {
          geom_changed = true;
        }
    }

  auto place = [](UI_ELEMENT* el, double abs_x, double abs_y, double cw, double ch)
    {
      if(!el || !el->GetBoundaryLine()) return;
      el->GetBoundaryLine()->x      = abs_x;
      el->GetBoundaryLine()->y      = abs_y;
      el->GetBoundaryLine()->width  = cw;
      el->GetBoundaryLine()->height = ch;
      el->SetIntrinsicWidth(cw);
      el->SetIntrinsicHeight(ch);
      el->SetXPosition(abs_x);
      el->SetYPosition(abs_y);
      if(el->GetType() == UI_ELEMENT_TYPE_FORM)
        {
          UI_BOUNDARYLINE* vis = ((UI_ELEMENT_FORM*)el)->GetVisibleRect();
          if(vis)
            {
              vis->x = abs_x; vis->y = abs_y; vis->width = cw; vis->height = ch;
            }
        }
    };

  // LED must stay an opaque "paintable" form (h<=28 & w<=120): otherwise RepaintCompactLegendForms
  // treats it as a toolbar legend strip and page-wipes it every frame.
  auto paint_led = [&]()
    {
      if(netstatus_led->GetBackgroundColor())
        {
          const bool online = netstatus_haveinternet;
          netstatus_led->GetBackgroundColor()->SetRed  (online ? 63  : 248);
          netstatus_led->GetBackgroundColor()->SetGreen(online ? 185 : 81);
          netstatus_led->GetBackgroundColor()->SetBlue (online ? 80  : 73);
          netstatus_led->GetBackgroundColor()->SetAlpha(255);
          netstatus_led->GetBackgroundColor()->SetValid(true);
          netstatus_led->SetBackgroundColorSet(true);
        }
      if(netstatus_led->GetColor() && netstatus_led->GetBackgroundColor())
        {
          netstatus_led->GetBackgroundColor()->CopyTo(netstatus_led->GetColor());
          netstatus_led->GetColor()->SetValid(true);
        }
      netstatus_led->SetVisible(true);
    };

  if(geom_changed)
    {
      // While elements still sit on the previous (often wider) AABB: drop rebuild snapshots so the
      // next RebuildAllAreas cannot resurrect the old left border after we shrink.
      InternetStatus_DropStaleCaches();

      double wipe_l = cluster_l;
      double wipe_t = cluster_t;
      double wipe_r = cluster_r;
      double wipe_b = cluster_b;
      if(netstatus_prev_valid)
        {
          if(netstatus_prev_l < wipe_l) wipe_l = netstatus_prev_l;
          if(netstatus_prev_t < wipe_t) wipe_t = netstatus_prev_t;
          if(netstatus_prev_r > wipe_r) wipe_r = netstatus_prev_r;
          if(netstatus_prev_b > wipe_b) wipe_b = netstatus_prev_b;
        }
      InternetStatus_WipeCluster(wipe_l, wipe_t, wipe_r, wipe_b);

      if(netstatus_form && netstatus_form->GetBoundaryLine())
        {
          place((UI_ELEMENT*)netstatus_form, frame_x, frame_bottom, frame_w, frame_h);
        }

      place((UI_ELEMENT*)netstatus_led  , led_x , led_y  , led   , led);
      place((UI_ELEMENT*)netstatus_state, text_x, state_y, text_w, line_h);
      place((UI_ELEMENT*)netstatus_ip   , text_x, ip_y   , text_w, line_h);
      place((UI_ELEMENT*)netstatus_udp  , text_x, udp_y  , text_w, line_h);

      if(netstatus_state) netstatus_state->SetTextAlign(UI_ELEMENT_TYPE_ALIGN_LEFT);
      if(netstatus_ip)    netstatus_ip->SetTextAlign(UI_ELEMENT_TYPE_ALIGN_LEFT);
      if(netstatus_udp)   netstatus_udp->SetTextAlign(UI_ELEMENT_TYPE_ALIGN_LEFT);

      paint_led();

      // If we shrank/moved left edge rightward, remember the pre-change wipe for post-chrome frames
      // (RebuildAllAreas / chrome can still stamp the old border column after this call returns).
      if(netstatus_prev_valid && (netstatus_prev_l < (cluster_l - 0.5)))
        {
          netstatus_ghost_l = wipe_l;
          netstatus_ghost_t = wipe_t;
          netstatus_ghost_r = wipe_r;
          netstatus_ghost_b = wipe_b;
          netstatus_ghost_frames = 5;
        }

      netstatus_prev_l = cluster_l;
      netstatus_prev_t = cluster_t;
      netstatus_prev_r = cluster_r;
      netstatus_prev_b = cluster_b;
      netstatus_prev_valid = true;

      // Geometry moved; arm DrawFrame repairs so chrome caption rebuild cannot leave a cropped LED.
      if(netstatus_repair_frames < 3) netstatus_repair_frames = 3;

      // The cluster wipe can eat the sparkline when the frame grows or shrinks into it.
      // A latency poll that does not move this AABB never reaches here.
      if(sat_geom_valid &&
         !((wipe_r < sat_l) || (wipe_l > sat_r) || (wipe_b < sat_t) || (wipe_t > sat_b)))
        {
          if(sat_repair_frames < 5) sat_repair_frames = 5;
        }
    }
   else
    {
      paint_led();
    }

  InternetStatus_PaintCluster();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::InternetStatus_Update(bool force)
* @brief      Paints the net LED from APPFLOW_EXTENDED InternetStatus (GEN-updated) + UDP/target CFG.
* @ingroup    UTILITIES
*
* @param[in]  force : When true, bypass the UI poll timer.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::InternetStatus_Update(bool force)
{
  if(!netstatus_led || !netstatus_state || !netstatus_ip || !netstatus_udp) return false;

  #ifndef APPFLOW_EXTENDED_INTERNETSTATUS_ACTIVE
  return false;
  #else

  // Never paint/remasure under an active modal (Draw_Text TextBackdrop path is disabled).
  if(!force && GEN_USERINTERFACE.Element_IsModalActive()) return true;

  if(!force && netstatus_timer &&
     (netstatus_timer->GetMeasureMilliSeconds() < (XDWORD)XTRACEMONITOR_NETSTATUS_POLL_MS))
    {
      return true;
    }

  if(netstatus_timer) netstatus_timer->Reset();

  APPFLOWEXTENDED_INTERNETSTATUS* inet = APPFLOW_EXTENDED.GetInternetStatus();
  APPFLOWINTERNETSERVICES*        svc  = inet ? inet->GetInternetServices() : NULL;
  if(!svc) return false;

  // Live values from GEN InternetServices (scheduler updates connection/latency/public IP off-UI).
  const bool   online   = svc->HaveInternetConnection();
  const XDWORD latency  = svc->GetInternetLatency();
  XSTRING*     publicip = svc->GetPublicIP();

  const bool online_changed = (online != netstatus_haveinternet);
  netstatus_haveinternet = online;

  // LED colour is the connection state; label stays "Conexion a internet" (+ latency when online).
  XSTRING state_line;
  if(online)
    {
      state_line.Format(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_CONEXION_A_INTERNET_MS), latency);
    }
   else
    {
      state_line.Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_CONEXION_A_INTERNET));
    }

  XSTRING ip_line;
  if(online && publicip && !publicip->IsEmpty())
    {
      ip_line.Format(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_IP_PUBLICA), publicip->Get());
    }
   else
    {
      ip_line.Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_IP_PUBLICA_2));
    }

  XTRACEMONITOR_CFG& cfg = XTRACEMONITOR_CFG::GetInstance(false);
  const int udp_port = cfg.ResolveUDPListenPort(cfg.GetUDPListenPort());
  XSTRING target_name;
  const int ntargets = cfg.GetTargetCount();
  for(int i = 0; i < ntargets; i++)
    {
      XTRACEMONITOR_CFG_TARGET target;
      if(!cfg.GetTarget(i, target)) continue;
      if(target.type != XTRACEMONITOR_CFG_TARGETTYPE_UDP) continue;
      if(target.port != udp_port) continue;
      target_name = target.name;
      break;
    }

  XSTRING udp_line;
  if(!target_name.IsEmpty())
    {
      udp_line.Format(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_UDP_PORT), udp_port, target_name.Get());
    }
   else
    {
      udp_line.Format(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_UDP_PORT_2), udp_port);
    }

  UI_SKINCANVAS* skin = NULL;
  UI_LAYOUT* layout = netstatus_state->GetLayout();
  if(layout && layout->GetSkin() && layout->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
    skin = (UI_SKINCANVAS*)layout->GetSkin();

  // XSTRING::Compare is strcmp-style: 0 = equal. Skip only when unchanged.
  auto apply_line = [&](UI_ELEMENT_TEXT* el, XSTRING& last, const XSTRING& now, bool force_set) -> bool
    {
      if(!el || !el->GetText()) return false;
      if(!force_set && !last.Compare(now.Get())) return false;
      // Never PrepareTextContentChange here: it PutBitmapNoAlpha's the previous language's
      // TextBackdrop (and may restore a stale wider FormBackdrop) right before ApplyGeometry
      // shrinks the frame — one line of Spanish ink then survives ES→EN. Opaque cluster wipe
      // + Discard in PaintCluster is the erase path for this widget.
      if(skin) skin->DiscardTextBackdrop(el);
      el->GetText()->Set(now.Get());
      last = now;
      el->SetMustReDraw(true);
      return true;
    };

  bool any = false;
  any |= apply_line(netstatus_state, netstatus_last_state, state_line, force);
  any |= apply_line(netstatus_ip   , netstatus_last_ip   , ip_line   , force);
  any |= apply_line(netstatus_udp  , netstatus_last_udp  , udp_line  , force);

  // LED colour via components (avoid CSV alpha ambiguity). Always refresh when online flips or forced.
  if((online_changed || force || any) && netstatus_led->GetBackgroundColor())
    {
      netstatus_led->GetBackgroundColor()->SetRed  (online ? 63  : 248);
      netstatus_led->GetBackgroundColor()->SetGreen(online ? 185 : 81);
      netstatus_led->GetBackgroundColor()->SetBlue (online ? 80  : 73);
      netstatus_led->GetBackgroundColor()->SetAlpha(255);
      netstatus_led->GetBackgroundColor()->SetValid(true);
      netstatus_led->SetBackgroundColorSet(true);
      if(netstatus_led->GetColor())
        {
          netstatus_led->GetColor()->SetRed  (online ? 63  : 248);
          netstatus_led->GetColor()->SetGreen(online ? 185 : 81);
          netstatus_led->GetColor()->SetBlue (online ? 80  : 73);
          netstatus_led->GetColor()->SetAlpha(255);
          netstatus_led->GetColor()->SetValid(true);
        }
    }

  // Content and/or LED change _ remasure + right-pack (UDP/latency/IP widths differ) then repaint.
  if(any || online_changed || force)
    {
      if(GetMainScreen())
        {
          const double sw = (double)GetMainScreen()->GetWidth();
          InternetStatus_ApplyGeometry(sw);
          SatChart_ApplyGeometry(sw);
          // Forced refresh follows a full page wipe (modal close, language, startup).
          // ApplyGeometry skips an unchanged sparkline box, so the wipe would leave it
          // blank until the next 1 Hz sample. Arm the post-chrome repair instead.
          // Config Accept already survives because ApplyColorTheme arms the same window.
          if(force && sat_geom_valid)
            {
              sat_dirty = true;
              if(sat_repair_frames < 5) sat_repair_frames = 5;
            }
        }
       else
        {
          InternetStatus_PaintCluster();
        }
    }

  return true;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_Resolve()
* @brief      Resolves the opstatus foot form and textbox, and seeds their geometry.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_Resolve()
{
  opstatus_form = (UI_ELEMENT_FORM*)GEN_USERINTERFACE.Element_Get(NL("opstatus"), UI_ELEMENT_TYPE_FORM);
  opstatus_text = (UI_ELEMENT_TEXTBOX*)GEN_USERINTERFACE.Element_Get(NL("opstatus_text"), UI_ELEMENT_TYPE_TEXTBOX);
  if(!opstatus_form || !opstatus_text) return false;

  if(!opstatus_click_timer)
    {
      opstatus_click_timer = GEN_XFACTORY.CreateTimer();
      if(!opstatus_click_timer) return false;
    }

  opstatus_click_timer->Reset();

  // Lock the foot bottom edge (grows upward from this Y).
  opstatus_foot_y = opstatus_form->GetYPosition();

  // Foot never scrolls (form/textbox default overflow is AUTO and XML overflow is not
  // applied to these element types at load time).
  OpStatus_DisableScroll();

  // Ensure the foot form paints above the console when expanded.
  GEN_USERINTERFACE.Element_PutToLastPositionLayout(opstatus_form);

  // Baseline is frozen on first real ContentHeight (see ApplyGeometry), not here.
  opstatus_last_baseline = 0.0f;
  opstatus_line_h        = 0.0f;

  return OpStatus_Refresh();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_FormatLine(const XTRACEMONITOR_OPSTATUS_ENTRY& entry, XSTRING& out)
* @brief      Builds one status foot line from a translate ID and optional Format args.
* @ingroup    UTILITIES
*
* @param[in]  entry : Stored status entry (ID + args).
* @param[out] out : Formatted line in the current language.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_FormatLine(const XTRACEMONITOR_OPSTATUS_ENTRY& entry, XSTRING& out)
{
  out.Empty();
  if(!entry.id) return false;

  XCHAR* mask = TL((XTRACEMONITOR_TRANSLATEID)entry.id);
  if(!mask) return false;

  if(entry.nargs == 0)
    {
      out.Set(mask);
      return true;
    }

  if(entry.nargs == 1)
    {
      out.Format(mask, entry.arg[0].Get());
      return true;
    }

  out.Format(mask, entry.arg[0].Get(), entry.arg[1].Get());
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_Log(XDWORD translate_id)
* @brief      Appends a status foot line with no Format arguments.
* @ingroup    UTILITIES
*
* @param[in]  translate_id : XTRACEMONITOR_TRANSLATEID sentence.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_Log(XDWORD translate_id)
{
  return OpStatus_Log(translate_id, NULL, NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_Log(XDWORD translate_id, XCHAR* arg0)
* @brief      Appends a status foot line with one Format argument.
* @ingroup    UTILITIES
*
* @param[in]  translate_id : XTRACEMONITOR_TRANSLATEID sentence.
* @param[in]  arg0 : First Format argument (not translated).
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_Log(XDWORD translate_id, XCHAR* arg0)
{
  return OpStatus_Log(translate_id, arg0, NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_Log(XDWORD translate_id, XCHAR* arg0, XCHAR* arg1)
* @brief      Appends a status foot entry (ID + args) and refreshes the foot text.
* @ingroup    UTILITIES
*
* @param[in]  translate_id : XTRACEMONITOR_TRANSLATEID sentence.
* @param[in]  arg0 : First Format argument (optional, not translated).
* @param[in]  arg1 : Second Format argument (optional, not translated).
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_Log(XDWORD translate_id, XCHAR* arg0, XCHAR* arg1)
{
  if(!translate_id) return false;

  XTRACEMONITOR_OPSTATUS_ENTRY entry;
  entry.id = translate_id;
  entry.nargs = 0;
  if(arg0)
    {
      entry.arg[0].Set(arg0);
      entry.nargs = 1;
    }
  if(arg1)
    {
      entry.arg[1].Set(arg1);
      entry.nargs = 2;
    }

  if(opstatus_count < XTRACEMONITOR_OPSTATUS_MAXLINES)
    {
      opstatus_msgs[opstatus_count] = entry;
      opstatus_count++;
    }
   else
    {
      for(XDWORD c=1; c<XTRACEMONITOR_OPSTATUS_MAXLINES; c++)
        {
          opstatus_msgs[c-1] = opstatus_msgs[c];
        }
      opstatus_msgs[XTRACEMONITOR_OPSTATUS_MAXLINES-1] = entry;
      opstatus_count = XTRACEMONITOR_OPSTATUS_MAXLINES;
    }

  return OpStatus_Refresh();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_Refresh()
* @brief      Rebuilds visible opstatus lines from stored IDs and applies foot geometry.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_Refresh()
{
  if(!opstatus_form || !opstatus_text) return false;

  XDWORD visible = 1;
  if(opstatus_expanded && (opstatus_count > 1))
    {
      visible = opstatus_count;
      if(visible > XTRACEMONITOR_OPSTATUS_MAXLINES) visible = XTRACEMONITOR_OPSTATUS_MAXLINES;
      if(visible < 1) visible = 1;
    }

  XSTRING body;
  if(opstatus_count == 0)
    {
      body.Empty();
    }
   else
    {
      XDWORD start = opstatus_count - visible;
      for(XDWORD c=start; c<opstatus_count; c++)
        {
          if(c > start) body.Add(NL("\n"));
          XSTRING line;
          OpStatus_FormatLine(opstatus_msgs[c], line);
          body.Add(line.Get());
        }
    }

  opstatus_text->GetText()->Set(body.Get());

  OpStatus_ApplyGeometry(visible);

  // Expand/collapse changes foot height. Draw_Form mismatch-restore would PutBitmapNoAlpha
  // the previous FormBackdrop over the console band; drop it before layout/redraw.
  if(opstatus_form && opstatus_form->GetLayout() && opstatus_form->GetLayout()->GetSkin() &&
     (opstatus_form->GetLayout()->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS))
    {
      ((UI_SKINCANVAS*)opstatus_form->GetLayout()->GetSkin())->DiscardFormBackdrop(opstatus_form);
    }

  Layout_ApplyConsoleAboveOpStatus(true);

  if(opstatus_expanded && (opstatus_count > 1)) GEN_USERINTERFACE.Element_PutToLastPositionLayout(opstatus_form);

  GEN_USERINTERFACE.Elements_SetToRedraw(opstatus_form);
  gui_console.SetToRedraw();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_DisableScroll()
* @brief      Forces hidden overflow on the opstatus form and textbox (no scroll bars).
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_DisableScroll()
{
  if(!opstatus_form || !opstatus_text) return false;

  opstatus_form->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_ALL, UI_OVERFLOW_HIDDEN);
  opstatus_form->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  opstatus_form->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);
  opstatus_form->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  opstatus_form->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);
  opstatus_form->Scroll_SetVisible(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  opstatus_form->Scroll_SetVisible(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);

  opstatus_text->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_ALL, UI_OVERFLOW_HIDDEN);
  opstatus_text->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  opstatus_text->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);
  opstatus_text->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  opstatus_text->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);
  opstatus_text->Scroll_SetVisible(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  opstatus_text->Scroll_SetVisible(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_ApplyGeometry(XDWORD visible_lines)
* @brief      Sizes the opstatus foot for collapsed or expanded visible line count.
*             Unchanged geometry is a no-op so idle UpdateInput does not rewrite the foot.
* @ingroup    UTILITIES
*
* @param[in]  visible_lines : Number of lines to show when expanded.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_ApplyGeometry(XDWORD visible_lines)
{
  if(!opstatus_form || !opstatus_text) return false;

  // Collapsed always shows exactly one line; ignore stale expanded counts.
  XDWORD visible = visible_lines;
  if(!opstatus_expanded) visible = 1;
  if(visible < 1) visible = 1;
  if(visible > XTRACEMONITOR_OPSTATUS_MAXLINES) visible = XTRACEMONITOR_OPSTATUS_MAXLINES;
  if(visible > opstatus_count && opstatus_count > 0) visible = opstatus_count;

  double foot_y = opstatus_foot_y;
  if(foot_y <= 0.0f) foot_y = opstatus_form->GetYPosition();

  double spacing  = (double)opstatus_text->GetLineSpacing();
  double sizefont = (double)opstatus_text->GetSizeFont();
  if(sizefont < 1.0f) sizefont = 12.0f;

  // Lock TextBox lineheight once from a single-line draw. Never overwrite afterwards
  // (multi-line content_h used to inflate line_h and prevent collapse).
  double content_h = opstatus_text->GetContentHeight();

  double collapsed_h_est = XTRACEMONITOR_OPSTATUS_PAD + XTRACEMONITOR_OPSTATUS_LINEHEIGHT;
  double temp_baseline   = foot_y - (collapsed_h_est * 0.5f) + (sizefont * 0.5f);

  if((opstatus_line_h < 1.0f) && (visible == 1) && (content_h > 1.0f))
    {
      // Preserve the pixel position of the last line while switching from the sizefont
      // estimate to the real TextBox lineheight (font_a + spacing).
      double prev_baseline = (opstatus_last_baseline > 0.0f) ? opstatus_last_baseline : temp_baseline;
      double font_a        = content_h - spacing;
      if(font_a < 1.0f) font_a = sizefont;
      // With estimate text_h=sizefont+spacing, last _ prev_baseline - sizefont + font_a.
      opstatus_last_baseline = prev_baseline - sizefont + font_a;
      opstatus_line_h        = content_h;
    }

  double line_h = opstatus_line_h;
  if(line_h < 1.0f) line_h = sizefont + spacing;

  double collapsed_h = collapsed_h_est;
  if(collapsed_h < (line_h + XTRACEMONITOR_OPSTATUS_PAD)) collapsed_h = line_h + XTRACEMONITOR_OPSTATUS_PAD;

  if(opstatus_last_baseline <= 0.0f) opstatus_last_baseline = temp_baseline;
  double last_baseline = opstatus_last_baseline;

  // TextBox: content_h = n*lineheight => last baseline = text_y - spacing (stable for any n).
  double text_h = (double)visible * line_h;
  if(text_h < line_h) text_h = line_h;
  double text_y = last_baseline + spacing;

  // Local Y constant (CalculePosition: abs = father_y - boundaryline.y). Must not depend on height.
  double text_local_y = foot_y - text_y;
  if(text_local_y < 0.0f) text_local_y = 0.0f;

  double box_top = text_y - text_h;
  double top_pad = (collapsed_h - line_h) * 0.5f;
  if(top_pad < 0.0f) top_pad = 0.0f;

  double new_h = collapsed_h;
  if(visible > 1)
    {
      new_h = (foot_y - box_top) + top_pad;
      if(new_h < collapsed_h) new_h = collapsed_h;
    }

  // Idle UpdateInput calls this every frame. Once line height is locked and the
  // foot already has this box, skip the scroll rewrite and the boundary stores.
  if((opstatus_line_h >= 1.0f) && opstatus_form->GetBoundaryLine() && opstatus_text->GetBoundaryLine())
    {
      UI_BOUNDARYLINE* form_bl = opstatus_form->GetBoundaryLine();
      UI_BOUNDARYLINE* text_bl = opstatus_text->GetBoundaryLine();
      bool same = (form_bl->height == new_h) &&
                  (opstatus_form->GetYPosition() == foot_y) &&
                  (text_bl->height == text_h) &&
                  (text_bl->y == text_local_y) &&
                  (opstatus_text->GetYPosition() == text_y);

      UI_BOUNDARYLINE* vis = opstatus_form->GetVisibleRect();
      if(same && vis)
        {
          same = (vis->y == foot_y) &&
                 (vis->height == new_h) &&
                 (vis->width == form_bl->width) &&
                 (vis->x == opstatus_form->GetXPosition());
        }

      if(same) return true;
    }

  OpStatus_DisableScroll();

  opstatus_form->GetBoundaryLine()->height = new_h;
  opstatus_form->SetIntrinsicHeight(new_h);
  opstatus_form->SetYPosition(foot_y);

  UI_BOUNDARYLINE* vis = opstatus_form->GetVisibleRect();
  if(vis)
    {
      vis->x      = opstatus_form->GetXPosition();
      vis->y      = foot_y;
      vis->width  = opstatus_form->GetBoundaryLine()->width;
      vis->height = new_h;
    }

  opstatus_text->GetBoundaryLine()->height = text_h;
  opstatus_text->SetIntrinsicHeight(text_h);
  opstatus_text->GetBoundaryLine()->y = text_local_y;
  opstatus_text->SetYPosition(text_y);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_SetExpanded(bool expanded)
* @brief      Expands or collapses the opstatus foot multi-line view.
* @ingroup    UTILITIES
*
* @param[in]  expanded : true to show the history stack; false for one line.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_SetExpanded(bool expanded)
{
  opstatus_expanded = expanded;
  return OpStatus_Refresh();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_ToggleExpanded()
* @brief      Toggles the opstatus foot between collapsed and expanded.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_ToggleExpanded()
{
  return OpStatus_SetExpanded(!opstatus_expanded);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_HitTest(int screen_x, int screen_y)
* @brief      Returns whether a screen point lies inside the opstatus foot.
* @ingroup    UTILITIES
*
* @param[in]  screen_x : Screen X coordinate.
* @param[in]  screen_y : Screen Y coordinate.
*
* @return     bool : true if the point is inside the foot; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_HitTest(int screen_x, int screen_y)
{
  if(!opstatus_form || !opstatus_form->GetBoundaryLine()) return false;

  double x = opstatus_form->GetXPosition();
  double y = (opstatus_foot_y > 0.0f) ? opstatus_foot_y : opstatus_form->GetYPosition();
  double w = opstatus_form->GetBoundaryLine()->width;
  double h = opstatus_form->GetBoundaryLine()->height;
  double top = y - h;

  if((double)screen_x < x || (double)screen_x >= (x + w)) return false;
  if((double)screen_y < top || (double)screen_y >= y) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_OnClick()
* @brief      Handles opstatus click / double-click expand toggle.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_OnClick()
{
  if(!opstatus_click_timer) return false;

  XQWORD elapsed = opstatus_click_timer->GetMeasureMilliSeconds();

  if(opstatus_click_armed && (elapsed <= XTRACEMONITOR_OPSTATUS_DBLCLICK_MS))
    {
      OpStatus_ToggleExpanded();
      opstatus_click_armed = false;
    }
   else
    {
      opstatus_click_armed = true;
    }

  opstatus_click_timer->Reset();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::OpStatus_UpdateInput()
* @brief      OpStatus input hook (double-click handled from UpdateInput release edge).
* @ingroup    UTILITIES
*
* @return     bool : true if the opstatus form is resolved; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::OpStatus_UpdateInput()
{
  // Double-click is handled on IsPressedWithRelease in UpdateInput (same edge as SELECCTION).
  // Keep this hook for symmetry with tree/valor input helpers.
  return (opstatus_form != NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Toolbar_SlotSetVisible(UI_ELEMENT* element, bool visible, XCHAR* legend_element_name)
* @brief      Shows or hides a shared-slot toolbar control without fade transition (avoids Stop/Run ghosts).
* @ingroup    UTILITIES
*
* @param[in]  element : Element to show or hide.
* @param[in]  visible : True to show; false to hide and restore the slot background.
* @param[in]  legend_element_name : Optional legend text element name under the slot.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Toolbar_SlotSetVisible(UI_ELEMENT* element, bool visible, XCHAR* legend_element_name)
{
  if(!element) return false;

  // Already in the desired state: leave the slot alone (re-redrawing the visible sibling
  // made the shared legend TextBackdrop re-capture the icon rim as a gray plate).
  if(element->IsVisible() == visible) return true;

  element->SetVisible(visible);

  // Same idiom as UI_System card swap: drop TOSHOW/TOHIDE so alpha fade cannot leave the sibling icon.
  element->SetTransitionStateShow(UI_ELEMENT_TRANSITION_STATE_SHOW_NONE);

  if(!visible)
    {
      // MultiOption has no RestoreOnHide cache (only FORM/MENU do). Layout also has no background
      // bitmap here, so EraseElementWithLayoutBackground is a no-op _ paint the page fill over the
      // shared slot AABB or alpha Stop/Run stack (green play over leftover red STOP).
      UI_LAYOUT* layout = element->GetLayout();
      if(layout && layout->GetSkin() && layout->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
        {
          UI_SKINCANVAS* skin   = (UI_SKINCANVAS*)layout->GetSkin();
          GRP2DCANVAS*   canvas = skin->GetCanvas();

          XVECTOR<UI_ELEMENT*>* compose = element->GetComposeElements();
          if(compose)
            {
              for(XDWORD c=0; c<compose->GetSize(); c++)
                {
                  UI_ELEMENT* option = compose->Get(c);
                  if(!option) continue;

                  XVECTOR<UI_ELEMENT*>* kids = option->GetComposeElements();
                  if(!kids) continue;

                  for(XDWORD k=0; k<kids->GetSize(); k++)
                    {
                      UI_ELEMENT* kid = kids->Get(k);
                      if(kid && kid->GetType() == UI_ELEMENT_TYPE_ANIMATION)
                        {
                          skin->DiscardAnimBackdrop(kid);
                          ((UI_ELEMENT_ANIMATION*)kid)->Stop();
                        }
                      if(kid && kid->GetType() == UI_ELEMENT_TYPE_TEXT)      skin->DiscardTextBackdrop(kid);
                    }
                }
            }

          // Do NOT EraseElementRebuildArea here: its pad intersects runstop-lbl and deletes the
          // legend TextBackdrop without restore (leaves the gray rim plate under "Parar").

          if(canvas && element->GetBoundaryLine())
            {
              double x = element->GetXPosition();
              double y = element->GetYPosition();
              double w = element->GetBoundaryLine()->width;
              double h = element->GetBoundaryLine()->height;
              const double pad = (double)UI_SKINCANVAS_PRESELECT_MAXEDGE;
              double left   = UI_BOUNDARYLINE_EdgeLeft  (x, w) - pad;
              double right  = UI_BOUNDARYLINE_EdgeRight (x, w) + pad;
              double top    = UI_BOUNDARYLINE_EdgeTop   (y, h) - pad;
              double bottom = UI_BOUNDARYLINE_EdgeBottom(y, h) + pad;

              // Cap wipe at the shared legend top so page fill never paints through the caption.
              XCHAR* legend_name = legend_element_name ? legend_element_name : NL("runstop-lbl");
              UI_ELEMENT* legend = GEN_USERINTERFACE.Element_Get(legend_name, UI_ELEMENT_TYPE_FORM);
              if(legend && legend->GetBoundaryLine())
                {
                  double legend_top = UI_BOUNDARYLINE_EdgeTop(legend->GetYPosition(), legend->GetBoundaryLine()->height);
                  if(bottom > legend_top) bottom = legend_top;
                }

              if(bottom > top)
                {
                  // Match active layout page background (Dark/Light Color Theme).
                  XBYTE pr = 24, pg = 28, pb = 36, pa = 255;
                  if(layout->GetBackground() && layout->GetBackground()->GetColor() &&
                     layout->GetBackground()->GetColor()->IsValid())
                    {
                      UI_COLOR* page = layout->GetBackground()->GetColor();
                      pr = page->GetRed(); pg = page->GetGreen(); pb = page->GetBlue(); pa = page->GetAlpha();
                    }
                  GRP2DCOLOR_RGBA8 fill(pr, pg, pb, pa);
                  GRP2DCOLOR_RGBA8 noline(0, 0, 0, 0);
                  canvas->SetFillColor(&fill);
                  canvas->SetLineColor(&noline);
                  canvas->SetLineWidth(1.0f);
                  canvas->Rectangle(left, bottom, right, top, true);
                }
            }
        }

      // Already wiped: do not leave MustReDraw (RestoreOnHide is a no-op for MULTIOPTION).
      element->SetMustReDraw(false);
      return true;
    }

  // Restart sprite loops on the face that becomes visible (Filtro_Figuras twin).
  XVECTOR<UI_ELEMENT*>* compose = element->GetComposeElements();
  if(compose)
    {
      for(XDWORD c=0; c<compose->GetSize(); c++)
        {
          UI_ELEMENT* option = compose->Get(c);
          if(!option) continue;
          XVECTOR<UI_ELEMENT*>* kids = option->GetComposeElements();
          if(!kids) continue;
          for(XDWORD k=0; k<kids->GetSize(); k++)
            {
              UI_ELEMENT* kid = kids->Get(k);
              if(kid && kid->GetType() == UI_ELEMENT_TYPE_ANIMATION)
                {
                  UI_ELEMENT_ANIMATION* anim = (UI_ELEMENT_ANIMATION*)kid;
                  if(anim->GetComposeElements() && anim->GetComposeElements()->GetSize() > 1)
                    anim->Play();
                }
            }
        }
    }

  GEN_USERINTERFACE.Elements_SetToRedraw(element, true);

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Filters_IsNonDefaultCommitted()
* @brief      True when committed CFG [filters] differs from factory defaults (text on or any level off).
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Filters_IsNonDefaultCommitted()
{
  XTRACEMONITOR_CFG& cfg = XTRACEMONITOR_CFG::GetInstance(false);

  if(cfg.Filters_IsTextActive()) return true;

  const int used = cfg.Filters_GetLevels() & (XTRACEMONITOR_CFG_FILTER_LEVEL_BLACK  |
                                              XTRACEMONITOR_CFG_FILTER_LEVEL_PURPLE |
                                              XTRACEMONITOR_CFG_FILTER_LEVEL_GREEN  |
                                              XTRACEMONITOR_CFG_FILTER_LEVEL_BLUE   |
                                              XTRACEMONITOR_CFG_FILTER_LEVEL_RED    |
                                              XTRACEMONITOR_CFG_FILTER_LEVEL_GRAY);
  const int all  = (XTRACEMONITOR_CFG_FILTER_LEVEL_BLACK  |
                    XTRACEMONITOR_CFG_FILTER_LEVEL_PURPLE |
                    XTRACEMONITOR_CFG_FILTER_LEVEL_GREEN  |
                    XTRACEMONITOR_CFG_FILTER_LEVEL_BLUE   |
                    XTRACEMONITOR_CFG_FILTER_LEVEL_RED    |
                    XTRACEMONITOR_CFG_FILTER_LEVEL_GRAY);

  return (used != all);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Toolbar_ApplyFilterBtnVisibility()
* @brief      Shows static Filtre or animated Filtro_Figuras twin from committed [filters] state.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Toolbar_ApplyFilterBtnVisibility()
{
  UI_ELEMENT* filter_btn        = GEN_USERINTERFACE.Element_Get(NL("filter-btn")       , UI_ELEMENT_TYPE_MULTIOPTION);
  UI_ELEMENT* filter_active_btn = GEN_USERINTERFACE.Element_Get(NL("filter-active-btn"), UI_ELEMENT_TYPE_MULTIOPTION);
  UI_ELEMENT* lbl               = GEN_USERINTERFACE.Element_Get(NL("filter-lbl")       , UI_ELEMENT_TYPE_FORM);

  const bool custom = Filters_IsNonDefaultCommitted();

  if(custom)
    {
      Toolbar_SlotSetVisible(filter_btn       , false, NL("filter-lbl"));
      Toolbar_SlotSetVisible(filter_active_btn, true , NL("filter-lbl"));
    }
   else
    {
      Toolbar_SlotSetVisible(filter_active_btn, false, NL("filter-lbl"));
      Toolbar_SlotSetVisible(filter_btn       , true , NL("filter-lbl"));
    }

  if(lbl) lbl->SetVisible(true);

  GEN_USERINTERFACE.ResetPreselect();

  return (filter_btn != NULL) || (filter_active_btn != NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Toolbar_SetWorkingMode(bool on)
* @brief      Sets workingmode and refreshes the shared Stop/Run toolbar slot (+ legend).
* @ingroup    UTILITIES
*
* @param[in]  on : True = working (Stop); false = paused (Arrancar).
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Toolbar_SetWorkingMode(bool on)
{
  workingmode = on;
  return Toolbar_ApplyRunStopVisibility();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Toolbar_ApplyRunStopVisibility()
* @brief      Shows Stop or Run in the shared toolbar slot according to workingmode.
* @ingroup    UTILITIES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Toolbar_ApplyRunStopVisibility()
{
  UI_ELEMENT*      stop_btn = GEN_USERINTERFACE.Element_Get(NL("stop-btn"), UI_ELEMENT_TYPE_MULTIOPTION);
  UI_ELEMENT*      run_btn  = GEN_USERINTERFACE.Element_Get(NL("run-btn") , UI_ELEMENT_TYPE_MULTIOPTION);
  UI_ELEMENT*      lbl      = GEN_USERINTERFACE.Element_Get(NL("runstop-lbl"), UI_ELEMENT_TYPE_FORM);
  UI_ELEMENT_TEXT* txt      = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("runstop-txt"), UI_ELEMENT_TYPE_TEXT);

  // Hide outgoing first (restore slot), then show incoming _ no transition fade.
  if(workingmode)
    {
      Toolbar_SlotSetVisible(run_btn , false);
      Toolbar_SlotSetVisible(stop_btn, true);
    }
   else
    {
      Toolbar_SlotSetVisible(stop_btn, false);
      Toolbar_SlotSetVisible(run_btn , true);
    }

  // Shared legend stays visible (after both buttons in XML); only the caption swaps.
  // Skip legend churn when the caption is already correct (Ini SetWorkingMode): re-Discard/
  // wash/redraw was re-centering the glyph box and misaligning vs clear/delstatus/_
  if(lbl) lbl->SetVisible(true);
  if(txt && txt->GetText())
    {
      XCHAR* legend = workingmode ? TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_BTN_STOP)
                                  : TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_BTN_RUN);

      if(txt->GetText()->Compare(legend))
        {
          UI_LAYOUT* layout = txt->GetLayout();
          if(!layout && lbl) layout = lbl->GetLayout();
          UI_SKINCANVAS* skin = NULL;
          if(layout && layout->GetSkin() && layout->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
            skin = (UI_SKINCANVAS*)layout->GetSkin();

          // Parar_Arrancar: GEN PrepareTextContentChange restores TextBackdrop (+ father form plate)
          // before the string swap so glyphs never stack. Do not CalculePosition / remasure.
          if(skin) skin->PrepareTextContentChange(txt);

          txt->GetText()->Set(legend);
          if(txt->GetMaskText())
            {
              if(workingmode) txt->GetMaskText()->Set(NL("#[BTN_STOP]"));
                         else txt->GetMaskText()->Set(NL("#[BTN_RUN]"));
            }

          txt->SetMustReDraw(true);
          GEN_USERINTERFACE.Elements_SetToRedraw(txt, true);
          if(lbl) GEN_USERINTERFACE.Elements_SetToRedraw(lbl, true);
        }
    }

  // Drop hover/press left on the button that just hid (shared toolbar slot).
  GEN_USERINTERFACE.ResetPreselect();

  return (stop_btn != NULL) || (run_btn != NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Toolbar_RelayoutLabels()
* @brief      Widen each toolbar legend to fit the current language string and re-center under its icon.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Toolbar_RelayoutLabels()
{
  struct SLOT
    {
      XCHAR* btn_a;
      XCHAR* btn_b;   // optional shared-slot sibling (run / filter-active)
      XCHAR* lbl;
    };

  static SLOT slots[] =
    {
      { NL("stop-btn")  , NL("run-btn")           , NL("runstop-lbl")   },
      { NL("filter-btn"), NL("filter-active-btn") , NL("filter-lbl")    },
      { NL("clear-btn") , NULL                    , NL("clear-lbl")     },
      { NL("delstatus-btn"), NULL                 , NL("delstatus-lbl") },
      { NL("save-btn")  , NULL                    , NL("save-lbl")      },
      { NL("dyndns-btn"), NULL                    , NL("dyndns-lbl")    },
      { NL("config-btn"), NULL                    , NL("config-lbl")    },
      { NL("exit-btn")  , NULL                    , NL("exit-lbl")      },
    };

  UI_LAYOUT* layout = GEN_USERINTERFACE.Layouts_Get(NL("xtracemonitor"));
  if(!layout) return false;

  UI_SKINCANVAS* skin = NULL;
  if(layout->GetSkin() && layout->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
    skin = (UI_SKINCANVAS*)layout->GetSkin();

  bool any = false;

  for(XDWORD s=0; s<(XDWORD)(sizeof(slots)/sizeof(slots[0])); s++)
    {
      UI_ELEMENT* btn = GEN_USERINTERFACE.Element_Get(slots[s].btn_a, UI_ELEMENT_TYPE_MULTIOPTION);
      if((!btn || !btn->IsVisible()) && slots[s].btn_b)
        {
          btn = GEN_USERINTERFACE.Element_Get(slots[s].btn_b, UI_ELEMENT_TYPE_MULTIOPTION);
        }

      UI_ELEMENT_FORM* lbl = (UI_ELEMENT_FORM*)GEN_USERINTERFACE.Element_Get(slots[s].lbl, UI_ELEMENT_TYPE_FORM);
      if(!btn || !lbl || !btn->GetBoundaryLine() || !lbl->GetBoundaryLine()) continue;

      UI_ELEMENT_TEXT* txt = NULL;
      XVECTOR<UI_ELEMENT*>* kids = lbl->GetComposeElements();
      if(kids)
        {
          for(XDWORD c=0; c<kids->GetSize(); c++)
            {
              UI_ELEMENT* kid = kids->Get(c);
              if(kid && kid->GetType() == UI_ELEMENT_TYPE_TEXT)
                {
                  txt = (UI_ELEMENT_TEXT*)kid;
                  break;
                }
            }
        }
      if(!txt || !txt->GetText() || txt->GetText()->IsEmpty()) continue;

      XDWORD sf = txt->GetSizeFont();
      if(sf < 1) sf = 11;

      double tw = 0.0;
      if(skin) tw = skin->GetWidthString(txt->GetText()->Get(), sf);
      if(tw < 1.0) tw = (double)txt->GetText()->GetSize() * (double)sf * 0.55;

      double new_w = tw + XTRACEMONITOR_LAYOUT_TOOLBAR_LBL_PAD;
      if(new_w < XTRACEMONITOR_LAYOUT_TOOLBAR_LBL_MIN_W) new_w = XTRACEMONITOR_LAYOUT_TOOLBAR_LBL_MIN_W;
      // Cap: stay inside neighbour gap + SkinCanvas compact-legend gate (width<=120).
      if(new_w > XTRACEMONITOR_LAYOUT_TOOLBAR_LBL_MAX_W) new_w = XTRACEMONITOR_LAYOUT_TOOLBAR_LBL_MAX_W;

      const double btn_w = btn->GetBoundaryLine()->width;
      const double btn_x = btn->GetXPosition();
      // XML uses top-left of the box; center legend under the 72px icon.
      const double btn_cx = btn_x + (btn_w * 0.5);
      const double new_x  = btn_cx - (new_w * 0.5);
      const double lbl_y  = lbl->GetYPosition();
      const double lbl_h  = lbl->GetBoundaryLine()->height > 0.0 ? lbl->GetBoundaryLine()->height : 14.0;

      const double old_w = lbl->GetBoundaryLine()->width;
      const double old_x = lbl->GetXPosition();
      double dw = old_w - new_w; if(dw < 0.0) dw = -dw;
      double dx = old_x - new_x; if(dx < 0.0) dx = -dx;
      // Always shrink legends that already exceeded the SkinCanvas compact gate / neighbour slot.
      if((dw < 0.5) && (dx < 0.5) && (old_w <= XTRACEMONITOR_LAYOUT_TOOLBAR_LBL_MAX_W + 0.5)) continue;

      // Wipe previous legend AABB (page fill) so a wider DE string does not leave clipped glyphs.
      // Keep the wipe inside the legend band (no upward pad into the bubble) and clamp
      // horizontally to this slot so neighbour icons are not page-filled.
      if(skin && skin->GetCanvas())
        {
          GRP2DCANVAS* canvas = skin->GetCanvas();
          const double pad = 1.0;
          const double slot_l = btn_x - ((XTRACEMONITOR_LAYOUT_TOOLBAR_PITCH - btn_w) * 0.5);
          const double slot_r = slot_l + XTRACEMONITOR_LAYOUT_TOOLBAR_PITCH;

          double left   = UI_BOUNDARYLINE_EdgeLeft  (old_x, old_w) - pad;
          double right  = UI_BOUNDARYLINE_EdgeRight (old_x, old_w) + pad;
          double top    = UI_BOUNDARYLINE_EdgeTop   (lbl_y, lbl_h);
          double bottom = UI_BOUNDARYLINE_EdgeBottom(lbl_y, lbl_h) + pad;
          // Also cover the new AABB if it grew/shifted.
          double nleft   = UI_BOUNDARYLINE_EdgeLeft  (new_x, new_w) - pad;
          double nright  = UI_BOUNDARYLINE_EdgeRight (new_x, new_w) + pad;
          if(nleft  < left)  left  = nleft;
          if(nright > right) right = nright;
          if(left  < slot_l) left  = slot_l;
          if(right > slot_r) right = slot_r;

          XBYTE pr = 24, pg = 28, pb = 36, pa = 255;
          if(layout->GetBackground() && layout->GetBackground()->GetColor() &&
             layout->GetBackground()->GetColor()->IsValid())
            {
              UI_COLOR* page = layout->GetBackground()->GetColor();
              pr = page->GetRed(); pg = page->GetGreen(); pb = page->GetBlue(); pa = page->GetAlpha();
            }
          GRP2DCOLOR_RGBA8 fill(pr, pg, pb, pa);
          GRP2DCOLOR_RGBA8 noline(0, 0, 0, 0);
          canvas->SetFillColor(&fill);
          canvas->SetLineColor(&noline);
          canvas->SetLineWidth(1.0f);
          if((bottom > top) && (right > left)) canvas->Rectangle(left, bottom, right, top, true);

          // After opaque page wipe: drop TextBackdrop without restore (same as InternetStatus_PaintCluster).
          skin->DiscardTextBackdrop(txt);
        }

      lbl->GetBoundaryLine()->x      = new_x;
      lbl->GetBoundaryLine()->y      = lbl_y;
      lbl->GetBoundaryLine()->width  = new_w;
      lbl->GetBoundaryLine()->height = lbl_h;
      lbl->SetIntrinsicWidth(new_w);
      lbl->SetIntrinsicHeight(lbl_h);
      lbl->SetXPosition(new_x);
      lbl->SetYPosition(lbl_y);

      UI_BOUNDARYLINE* vis = lbl->GetVisibleRect();
      if(vis)
        {
          vis->x = new_x; vis->y = lbl_y; vis->width = new_w; vis->height = lbl_h;
        }

      // Keep the TEXT child filling the legend form (center align stays in XML).
      if(txt->GetBoundaryLine())
        {
          txt->GetBoundaryLine()->width  = new_w;
          txt->GetBoundaryLine()->height  = lbl_h;
          txt->SetIntrinsicWidth(new_w);
          txt->SetIntrinsicHeight(lbl_h);
          txt->SetXPosition(new_x);
          txt->SetYPosition(lbl_y);
        }

      txt->SetMustReDraw(true);
      lbl->SetMustReDraw(true);
      GEN_USERINTERFACE.Elements_SetToRedraw(lbl, true);
      any = true;
    }

  return any;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Toolbar_PreserveBubbles()
* @brief      Keep toolbar PNG bubbles off a global MustReDraw cascade.
* @note       Elements_SetToRedraw marks every root dirty. If all toolbar MULTIOPTIONs enter
*             Draw_MultiOption's MustReDraw peel together, each calls
*             OptionBackdrop_InvalidateOverlapping(..., force) and drops neighbours' Anim/Option
*             backdrops without restoring. The next ungated face paint then PutBitmapAlpha's the
*             glass PNG onto itself — opacity stacks (language change, modal open/close, …).
*             Call after any global SetToRedraw; legends/modals still redraw.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Toolbar_PreserveBubbles()
{
  static XCHAR* btns[] =
    {
      NL("stop-btn")        ,
      NL("run-btn")         ,
      NL("filter-btn")      ,
      NL("filter-active-btn"),
      NL("clear-btn")       ,
      NL("delstatus-btn")   ,
      NL("save-btn")        ,
      NL("dyndns-btn")      ,
      NL("config-btn")      ,
      NL("exit-btn")        ,
    };

  // Iterative clear (root + faces + image/anim children) — avoid MustReDraw peel cascade.
  bool any = false;
  for(XDWORD i=0; i<(XDWORD)(sizeof(btns)/sizeof(btns[0])); i++)
    {
      UI_ELEMENT* btn = GEN_USERINTERFACE.Element_Get(btns[i], UI_ELEMENT_TYPE_MULTIOPTION);
      if(!btn) continue;

      btn->SetMustReDraw(false);
      XVECTOR<UI_ELEMENT*>* faces = btn->GetComposeElements();
      if(faces)
        {
          for(XDWORD f=0; f<faces->GetSize(); f++)
            {
              UI_ELEMENT* face = faces->Get(f);
              if(!face) continue;
              face->SetMustReDraw(false);
              XVECTOR<UI_ELEMENT*>* kids = face->GetComposeElements();
              if(!kids) continue;
              for(XDWORD k=0; k<kids->GetSize(); k++)
                {
                  UI_ELEMENT* kid = kids->Get(k);
                  if(!kid) continue;
                  kid->SetMustReDraw(false);
                  XVECTOR<UI_ELEMENT*>* grand = kid->GetComposeElements();
                  if(!grand) continue;
                  for(XDWORD g=0; g<grand->GetSize(); g++)
                    {
                      UI_ELEMENT* leaf = grand->Get(g);
                      if(leaf) leaf->SetMustReDraw(false);
                    }
                }
            }
        }
      any = true;
    }

  return any;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::Toolbar_ReseedBubbles()
* @brief      Page-seed each toolbar glass bubble and paint it once (no alpha stack).
* @note       Opening a modal dirties every MULTIOPTION; the MustReDraw peel drops neighbours'
*             AnimBackdrops and the pressed-face PNG blends onto itself. Call after
*             Toolbar_PreserveBubbles(): opaque page fill under each slot, discard caches, Draw
*             one bubble at a time so Capture sees page-only.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::Toolbar_ReseedBubbles()
{
  struct SLOT { XCHAR* btn; XCHAR* lbl; };
  static SLOT slots[] =
    {
      { NL("stop-btn")        , NL("runstop-lbl")   },
      { NL("run-btn")         , NL("runstop-lbl")   },
      { NL("filter-btn")      , NL("filter-lbl")    },
      { NL("filter-active-btn"), NL("filter-lbl")   },
      { NL("clear-btn")       , NL("clear-lbl")     },
      { NL("delstatus-btn")   , NL("delstatus-lbl") },
      { NL("save-btn")        , NL("save-lbl")      },
      { NL("dyndns-btn")      , NL("dyndns-lbl")    },
      { NL("config-btn")      , NL("config-lbl")    },
      { NL("exit-btn")        , NL("exit-lbl")      },
    };

  UI_LAYOUT* layout = GEN_USERINTERFACE.Layouts_Get(NL("xtracemonitor"));
  if(!layout || !layout->GetSkin() || layout->GetSkin()->GetDrawMode() != UI_SKIN_DRAWMODE_CANVAS) return false;

  UI_SKINCANVAS* skin = (UI_SKINCANVAS*)layout->GetSkin();
  GRP2DCANVAS*   canvas = skin ? skin->GetCanvas() : NULL;
  if(!skin || !canvas) return false;

  XBYTE pr = 24, pg = 28, pb = 36, pa = 255;
  if(layout->GetBackground() && layout->GetBackground()->GetColor() && layout->GetBackground()->GetColor()->IsValid())
    {
      UI_COLOR* page = layout->GetBackground()->GetColor();
      pr = page->GetRed(); pg = page->GetGreen(); pb = page->GetBlue(); pa = page->GetAlpha();
    }
  GRP2DCOLOR_RGBA8 fill(pr, pg, pb, pa);
  GRP2DCOLOR_RGBA8 noline(0, 0, 0, 0);

  bool any = false;

  for(XDWORD i=0; i<(XDWORD)(sizeof(slots)/sizeof(slots[0])); i++)
    {
      UI_ELEMENT* btn = GEN_USERINTERFACE.Element_Get(slots[i].btn, UI_ELEMENT_TYPE_MULTIOPTION);
      if(!btn || !btn->IsVisible() || !btn->GetBoundaryLine()) continue;

      double x = btn->GetXPosition();
      double y = btn->GetYPosition();
      double w = btn->GetBoundaryLine()->width;
      double h = btn->GetBoundaryLine()->height;
      const double pad = (double)UI_SKINCANVAS_PRESELECT_MAXEDGE;
      double left   = UI_BOUNDARYLINE_EdgeLeft  (x, w) - pad;
      double right  = UI_BOUNDARYLINE_EdgeRight (x, w) + pad;
      double top    = UI_BOUNDARYLINE_EdgeTop   (y, h) - pad;
      double bottom = UI_BOUNDARYLINE_EdgeBottom(y, h) + pad;

      UI_ELEMENT* legend = GEN_USERINTERFACE.Element_Get(slots[i].lbl, UI_ELEMENT_TYPE_FORM);
      if(legend && legend->GetBoundaryLine())
        {
          double legend_top = UI_BOUNDARYLINE_EdgeTop(legend->GetYPosition(), legend->GetBoundaryLine()->height);
          if(bottom > legend_top) bottom = legend_top;
        }

      if(bottom > top)
        {
          canvas->SetFillColor(&fill);
          canvas->SetLineColor(&noline);
          canvas->SetLineWidth(1.0f);
          canvas->Rectangle(left, bottom, right, top, true);
        }

      XVECTOR<UI_ELEMENT*>* faces = btn->GetComposeElements();
      if(faces)
        {
          for(XDWORD f=0; f<faces->GetSize(); f++)
            {
              UI_ELEMENT* face = faces->Get(f);
              if(!face) continue;
              skin->DiscardOptionBackdrop(face);
              face->SetMustReDraw(true);

              XVECTOR<UI_ELEMENT*>* kids = face->GetComposeElements();
              if(!kids) continue;
              for(XDWORD k=0; k<kids->GetSize(); k++)
                {
                  UI_ELEMENT* kid = kids->Get(k);
                  if(!kid) continue;
                  if(kid->GetType() == UI_ELEMENT_TYPE_ANIMATION) skin->DiscardAnimBackdrop(kid);
                  if(kid->GetType() == UI_ELEMENT_TYPE_OPTION)    skin->DiscardOptionBackdrop(kid);
                  kid->SetMustReDraw(true);
                  XVECTOR<UI_ELEMENT*>* grand = kid->GetComposeElements();
                  if(!grand) continue;
                  for(XDWORD g=0; g<grand->GetSize(); g++)
                    {
                      UI_ELEMENT* leaf = grand->Get(g);
                      if(!leaf) continue;
                      if(leaf->GetType() == UI_ELEMENT_TYPE_ANIMATION) skin->DiscardAnimBackdrop(leaf);
                      leaf->SetMustReDraw(true);
                    }
                }
            }
        }

      btn->SetMustReDraw(true);
      skin->Draw(btn);
      btn->SetMustReDraw(false);

      if(faces)
        {
          for(XDWORD f=0; f<faces->GetSize(); f++)
            {
              UI_ELEMENT* face = faces->Get(f);
              if(!face) continue;
              face->SetMustReDraw(false);
              XVECTOR<UI_ELEMENT*>* kids = face->GetComposeElements();
              if(!kids) continue;
              for(XDWORD k=0; k<kids->GetSize(); k++)
                {
                  UI_ELEMENT* kid = kids->Get(k);
                  if(!kid) continue;
                  kid->SetMustReDraw(false);
                  XVECTOR<UI_ELEMENT*>* grand = kid->GetComposeElements();
                  if(!grand) continue;
                  for(XDWORD g=0; g<grand->GetSize(); g++)
                    {
                      UI_ELEMENT* leaf = grand->Get(g);
                      if(leaf) leaf->SetMustReDraw(false);
                    }
                }
            }
        }

      if(legend)
        {
          legend->SetMustReDraw(true);
          GEN_USERINTERFACE.Elements_SetToRedraw(legend, true);
        }

      any = true;
    }

  return any;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::BrandToolbar_SetVersion()
* @brief      Fills brand-ver-lbl with APPLICATION_* version, About gen_ink color, centered under brand.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::BrandToolbar_SetVersion()
{
  UI_ELEMENT_IMAGE* brand = (UI_ELEMENT_IMAGE*)GEN_USERINTERFACE.Element_Get(NL("brand_toolbar"), UI_ELEMENT_TYPE_IMAGE);
  UI_ELEMENT_FORM*  lbl   = (UI_ELEMENT_FORM*)GEN_USERINTERFACE.Element_Get(NL("brand-ver-lbl"), UI_ELEMENT_TYPE_FORM);
  if(!brand || !lbl || !brand->GetBoundaryLine() || !lbl->GetBoundaryLine()) return false;

  UI_ELEMENT_TEXT* txt = NULL;
  XVECTOR<UI_ELEMENT*>* kids = lbl->GetComposeElements();
  if(kids)
    {
      for(XDWORD c=0; c<kids->GetSize(); c++)
        {
          UI_ELEMENT* kid = kids->Get(c);
          if(kid && kid->GetType() == UI_ELEMENT_TYPE_TEXT)
            {
              txt = (UI_ELEMENT_TEXT*)kid;
              break;
            }
        }
    }
  if(!txt || !txt->GetText()) return false;

  XSTRING ver;
  ver.AddFormat(NL("Ver. %d.%d.%d"), APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR);
  txt->GetText()->Set(ver.Get());
  txt->SetFontFace(NL("bold"));

  if(txt->GetColor())
    {
      txt->GetColor()->SetRed  ((XBYTE)XTRACEMONITOR_ABOUTMODAL_VERSION_R);
      txt->GetColor()->SetGreen((XBYTE)XTRACEMONITOR_ABOUTMODAL_VERSION_G);
      txt->GetColor()->SetBlue ((XBYTE)XTRACEMONITOR_ABOUTMODAL_VERSION_B);
      txt->GetColor()->SetAlpha(255);
      txt->GetColor()->SetValid(true);
      txt->SetColorSet(true);
    }

  UI_LAYOUT* layout = GEN_USERINTERFACE.Layouts_Get(NL("xtracemonitor"));
  UI_SKINCANVAS* skin = NULL;
  if(layout && layout->GetSkin() && layout->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
    skin = (UI_SKINCANVAS*)layout->GetSkin();

  XDWORD sf = txt->GetSizeFont();
  if(sf < 1) sf = 13;
  txt->SetSizeFont(sf);

  double tw = 0.0;
  if(skin)
    {
      GRP2DCANVAS* canvas = skin->GetCanvas();
      XSTRING prev_face;
      if(canvas)
        {
          XSTRING* selected = canvas->VectorFont_GetSelected();
          if(selected && !selected->IsEmpty()) prev_face = selected->Get();
          canvas->VectorFont_Select(NL("bold"));
        }
      tw = skin->GetWidthString(txt->GetText()->Get(), sf);
      if(canvas)
        {
          if(!prev_face.IsEmpty()) canvas->VectorFont_Select(prev_face.Get());
           else                    canvas->VectorFont_Select(GRP2DCANVAS_VECTORFONT_DEFAULT);
        }
    }
  if(tw < 1.0) tw = (double)txt->GetText()->GetSize() * (double)sf * 0.55;

  double new_w = tw + XTRACEMONITOR_LAYOUT_TOOLBAR_LBL_PAD;
  if(new_w < XTRACEMONITOR_LAYOUT_TOOLBAR_LBL_MIN_W) new_w = XTRACEMONITOR_LAYOUT_TOOLBAR_LBL_MIN_W;
  // Center under brand: label may be wider than the icon ("Ver. x.x.x").
  const double brand_w = brand->GetBoundaryLine()->width;

  const double brand_cx = brand->GetXPosition() + (brand_w * 0.5);
  const double new_x    = brand_cx - (new_w * 0.5);
  // Same vertical band as the bubble legends (runstop-lbl / filter-lbl / …).
  UI_ELEMENT* ref_lbl = GEN_USERINTERFACE.Element_Get(NL("runstop-lbl"), UI_ELEMENT_TYPE_FORM);
  double lbl_y = (ref_lbl && ref_lbl->GetBoundaryLine()) ? ref_lbl->GetYPosition() : 126.0;
  double lbl_h = lbl->GetBoundaryLine()->height > 0.0 ? lbl->GetBoundaryLine()->height : 16.0;
  if(lbl_h < (double)sf + 2.0) lbl_h = (double)sf + 2.0;

  lbl->GetBoundaryLine()->x      = new_x;
  lbl->GetBoundaryLine()->y      = lbl_y;
  lbl->GetBoundaryLine()->width  = new_w;
  lbl->GetBoundaryLine()->height = lbl_h;
  lbl->SetIntrinsicWidth(new_w);
  lbl->SetIntrinsicHeight(lbl_h);
  lbl->SetXPosition(new_x);
  lbl->SetYPosition(lbl_y);

  UI_BOUNDARYLINE* vis = lbl->GetVisibleRect();
  if(vis)
    {
      vis->x = new_x; vis->y = lbl_y; vis->width = new_w; vis->height = lbl_h;
    }

  if(txt->GetBoundaryLine())
    {
      txt->GetBoundaryLine()->width  = new_w;
      txt->GetBoundaryLine()->height = lbl_h;
      txt->SetIntrinsicWidth(new_w);
      txt->SetIntrinsicHeight(lbl_h);
      txt->SetXPosition(new_x);
      txt->SetYPosition(lbl_y);
    }

  txt->SetMustReDraw(true);
  lbl->SetMustReDraw(true);
  GEN_USERINTERFACE.Elements_SetToRedraw(lbl, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::UserInterface_AfterLanguageChange()
* @brief      After Layouts_ApplyTranslations: fit toolbar legends, resize netstatus, refresh content dirt.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::UserInterface_AfterLanguageChange()
{
  Toolbar_RelayoutLabels();
  BrandToolbar_SetVersion();

  // Radiogroup titles are plain XSTRING attributes (not #[TRANSLATE] masks).
  auto set_group_title = [](XCHAR* name, XTRACEMONITOR_TRANSLATEID id)
    {
      UI_ELEMENT_RADIOGROUP* group = (UI_ELEMENT_RADIOGROUP*)GEN_USERINTERFACE.Element_Get(name, UI_ELEMENT_TYPE_RADIOGROUP);
      if(!group) return;
      group->SetTitle(TL(id));
      group->SetMustReDraw(true);
      GEN_USERINTERFACE.Elements_SetToRedraw(group, true);
    };
  set_group_title(NL("color_theme_group") , XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_GROUP_COLOR_THEME);
  set_group_title(NL("dyndns_group")      , XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_GROUP_DYNDNS);
  set_group_title(NL("text_filter_group") , XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_GROUP_TEXT_FILTER);
  set_group_title(NL("level_filter_group"), XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_GROUP_LEVEL_FILTER);

  // Window / chrome caption stays at startup language unless rebuilt here.
  if(GetMainScreen() && GetMainScreen()->GetTitle())
    {
      XSTRING title;
      title = TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_WINDOW_TITLE);
      GetMainScreen()->GetTitle()->Set(title.Get());

      UI_LAYOUT* chrome = GEN_USERINTERFACE.Layouts_Get(NL("chrome"));
      if(!chrome && GetMainScreen()->GetCFGChromesLayout()) chrome = GetMainScreen()->GetCFGChromesLayout();
      if(chrome)
        {
          UI_ELEMENT* title_el = chrome->Elements_Get(UI_ELEMENT_CHROMEROLE_TITLE);
          if(title_el && title_el->GetType() == UI_ELEMENT_TYPE_TEXT)
            {
              UI_ELEMENT_TEXT* title_txt = (UI_ELEMENT_TEXT*)title_el;
              if(chrome->GetSkin() && chrome->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
                {
                  ((UI_SKINCANVAS*)chrome->GetSkin())->PrepareTextContentChange(title_txt);
                }
              title_txt->GetText()->Set(title.Get());
              title_txt->SetMustReDraw(true);
              GEN_USERINTERFACE.Elements_SetToRedraw(title_txt, true);
            }
        }

      // Keep Android maximize hidden / margins packed after chrome title rebuild.
      Chrome_ApplyAndroidConstraints();
    }

  // Dirt translated #[TRANSLATE] labels first. Netstatus remasure/wipe runs AFTER so DropStaleCaches
  // sees the last Spanish rebuild areas and the ghost wipe covers the post-dirt RebuildAllAreas.
  UI_LAYOUT* xtm = GEN_USERINTERFACE.Layouts_Get(NL("xtracemonitor"));
  if(xtm) xtm->Elements_SetToRedraw();

  // Do not let toolbar glass bubbles join that dirt pass (alpha stack on language change).
  Toolbar_PreserveBubbles();

  UI_LAYOUT* cfg = GEN_USERINTERFACE.Layouts_Get(NL("config_modal"));
  if(cfg) cfg->Elements_SetToRedraw();
  UI_LAYOUT* flt = GEN_USERINTERFACE.Layouts_Get(NL("filters_modal"));
  if(flt) flt->Elements_SetToRedraw();
  UI_LAYOUT* abt = GEN_USERINTERFACE.Layouts_Get(NL("about_modal"));
  if(abt) abt->Elements_SetToRedraw();
  UI_LAYOUT* sav = GEN_USERINTERFACE.Layouts_Get(NL("save_modal"));
  if(sav) sav->Elements_SetToRedraw();
  UI_LAYOUT* dyn = GEN_USERINTERFACE.Layouts_Get(NL("dyndns_modal"));
  if(dyn) dyn->Elements_SetToRedraw();

  // Tree fixed folders + IP counters + valor headers (not #[TRANSLATE] masks).
  origins.RefreshFixedLabels();
  gui_varstatus.ApplyHeaderCaptions();

  // OpStatus lines: rebuild from stored translate IDs + args.
  OpStatus_Refresh();

  // TL()-driven netstatus: force refresh + remasure last (DropStaleCaches + ghost frames).
  InternetStatus_Update(true);

  if(brand_repair_frames < 5) brand_repair_frames = 5;
  if(sat_repair_frames < 5) sat_repair_frames = 5;
  BrandMonitor_RepaintAfterChrome();
  if(!GEN_USERINTERFACE.Element_IsModalActive())
    {
      InternetStatus_RepaintAfterChrome();
      SatChart_RepaintAfterChrome();
    }
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::ApplyColorTheme(int colortheme)
* @brief      Applies Dark/Light chrome (page, panels, strokes, fonts) from CFG tokens / CSS :root.
* @ingroup    UTILITIES
*
* @param[in]  colortheme : XTRACEMONITOR_CFG_COLORTHEME_* integer (INVALID resolves to default Dark).
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::ApplyColorTheme(int colortheme)
{
  XTRACEMONITOR_CFG& cfg = XTRACEMONITOR_CFG::GetInstance(false);
  colortheme = cfg.ResolveColorTheme(colortheme);
  const bool light = (colortheme == XTRACEMONITOR_CFG_COLORTHEME_LIGHT);

  // Keep in sync with xtracemonitor.css :root tokens (var() is parse-time; runtime remaps below).
  // UI_COLOR CSV 4th field is alpha PERCENT (0-100), not 0-255.
  // Light page = classic Windows BTNFACE / old XTM toolbar fill (240,240,240).
  XCHAR* page_bg     = light ? NL("240,240,240,100") : NL("24,28,36,100");
  XCHAR* console_bg  = light ? NL("250,250,252,100") : NL("12,14,18,100");
  // Light frame slightly darker than page so panel edges stay visible on white washes.
  XCHAR* frame_line  = light ? NL("140,150,165,100") : NL("70,80,95,100");
  XCHAR* label_ink   = light ? NL("40,44,52,100")    : NL("200,208,220,100");

  auto set_named = [](XCHAR* name, XCHAR* rgba) -> void
    {
      XSTRING* existing = GEN_UI_COLORS.Get(name);
      if(existing) existing->Set(rgba);
       else         GEN_UI_COLORS.Add(name, rgba);
    };

  set_named(NL("label_ink")   , label_ink);
  set_named(NL("frame_line")  , frame_line);
  set_named(NL("console_back"), console_bg);

  // Only the app layouts. Never touch GEN custom window chrome ("chrome" from
  // defaultwindowschromes.zip): caption fill, white title, SVG buttons and app icon.
  XVECTOR<UI_LAYOUT*>* layouts = GEN_USERINTERFACE.Layouts_GetAll();
  if(layouts)
    {
      for(XDWORD i=0; i<layouts->GetSize(); i++)
        {
          UI_LAYOUT* layout = layouts->Get(i);
          if(!layout || !layout->GetNameID()) continue;

          const bool is_app_layout = (!layout->GetNameID()->Compare(NL("xtracemonitor"), true) ||
                                      !layout->GetNameID()->Compare(NL("config_modal") , true) ||
                                      !layout->GetNameID()->Compare(NL("filters_modal"), true) ||
                                      !layout->GetNameID()->Compare(NL("about_modal")  , true) ||
                                      !layout->GetNameID()->Compare(NL("save_modal")   , true) ||
                                      !layout->GetNameID()->Compare(NL("dyndns_modal") , true));
          if(!is_app_layout) continue;

          if(layout->GetBackground() && layout->GetBackground()->GetColor())
            {
              layout->GetBackground()->GetColor()->SetFromString(page_bg);
              layout->GetBackground()->GetColor()->SetValid(true);
            }

          ApplyColorTheme_PatchStyleSheet(layout->GetStyleSheet(), light);

          XVECTOR<UI_ELEMENT*>* elements = layout->Elements_Get();
          if(!elements) continue;
          for(XDWORD e=0; e<elements->GetSize(); e++)
            {
              ApplyColorTheme_Element(elements->Get(e), light);
            }
        }
    }

  // Drop stale Form/Anim/Option backdrops (black plates under chrome SVGs on Light) then repaint.
  XVECTOR<UI_LAYOUT*>* all_layouts = GEN_USERINTERFACE.Layouts_GetAll();
  if(all_layouts)
    {
      for(XDWORD i=0; i<all_layouts->GetSize(); i++)
        {
          UI_LAYOUT* layout = all_layouts->Get(i);
          if(!layout || !layout->GetSkin()) continue;
          if(layout->GetSkin()->GetDrawMode() != UI_SKIN_DRAWMODE_CANVAS) continue;
          ((UI_SKINCANVAS*)layout->GetSkin())->InvalidateCompositionCaches();
        }
    }

  // Net-status frame + text plates match valor/console (console_back / frame_line / label_ink).
  if(netstatus_form)
    {
      netstatus_form->SetRoundRect(4);
      netstatus_form->SetBorderWidth(1.0);
      netstatus_form->SetBorderColorFromString(light ? NL("140,150,165,255") : NL("70,80,95,255"));
      if(netstatus_form->GetBackgroundColor())
        {
          netstatus_form->GetBackgroundColor()->SetFromString(light ? NL("250,250,252,255") : NL("12,14,18,255"));
          netstatus_form->SetBackgroundColorSet(true);
        }
      netstatus_form->SetMustReDraw(true);
    }

  auto theme_net_ink = [&](UI_ELEMENT_TEXT* el)
    {
      if(!el) return;
      if(el->GetColor())
        {
          if(light)
            {
              el->GetColor()->SetRed(40); el->GetColor()->SetGreen(44); el->GetColor()->SetBlue(52);
            }
           else
            {
              el->GetColor()->SetRed(220); el->GetColor()->SetGreen(226); el->GetColor()->SetBlue(235);
            }
          el->GetColor()->SetAlpha(255);
          el->GetColor()->SetValid(true);
        }
      if(el->GetBackgroundColor())
        {
          // Same fill as the netstatus frame (console_back) so glyphs do not flash a page plate.
          if(light)
            {
              el->GetBackgroundColor()->SetRed(250);
              el->GetBackgroundColor()->SetGreen(250);
              el->GetBackgroundColor()->SetBlue(252);
            }
           else
            {
              el->GetBackgroundColor()->SetRed(12);
              el->GetBackgroundColor()->SetGreen(14);
              el->GetBackgroundColor()->SetBlue(18);
            }
          el->GetBackgroundColor()->SetAlpha(255);
          el->GetBackgroundColor()->SetValid(true);
          el->SetBackgroundColorSet(true);
        }
      el->SetMustReDraw(true);
    };
  theme_net_ink(netstatus_state);
  theme_net_ink(netstatus_ip);
  theme_net_ink(netstatus_udp);

  // Chrome zip often loads after Ini (first canvas). Retry from DrawFrame until RefreshChrome sticks.
  chrome_theme_dirty = true;
  ApplyColorTheme_RefreshChrome(light);

  // About GEN mark: white on Dark, black on Light.
  form_about.ApplyTheme(light);
  if(form_about.IsVisible()) form_about.ApplyGeometry();
  if(form_dyndns.IsVisible()) form_dyndns.ApplyGeometry();

  BrandToolbar_SetVersion();

  GEN_USERINTERFACE.Layout_PutBackground();
  GEN_USERINTERFACE.Elements_SetToRedraw();
  if(brand_repair_frames < 5) brand_repair_frames = 5;
  BrandMonitor_RepaintAfterChrome();
  if(GetMainScreen())
    {
      const double sw = (double)GetMainScreen()->GetWidth();
      InternetStatus_ApplyGeometry(sw);
      SatChart_ApplyGeometry(sw);
    }
   else
    {
      InternetStatus_RepaintAfterChrome();
    }
  // Box often stays put across a theme change; still redraw ink for the new palette.
  sat_dirty = true;
  SatChart_Paint();
  if(sat_repair_frames < 5) sat_repair_frames = 5;

  OpStatus_Log(light ? (XDWORD)XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_COLOR_THEME_LIGHT
                     : (XDWORD)XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_COLOR_THEME_DARK);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::ApplyColorTheme_RefreshChrome(bool light)
* @brief      Themes GEN custom window chrome caption/title for Dark/Light without touching SVG glyphs.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::ApplyColorTheme_RefreshChrome(bool light)
{
  UI_LAYOUT* chrome = GEN_USERINTERFACE.Layouts_Get(NL("chrome"));
  if(!chrome) return false;

  // App-level Light/Dark focus-frame color (GEN stores both; active color follows this theme).
  if(GetMainScreen() && GetMainScreen()->GetCFGChromes())
    {
      GetMainScreen()->GetCFGChromes()->ApplyFocusFrameTheme(light);
    }

  // Chrome caption bar (= Windows custom chrome toolbar) matches the app page in every scheme.
  // Opaque page fill so SVG soft edges never composite onto a leftover black AnimBackdrop plate.
  // UI_COLOR CSV 4th field is alpha PERCENT (0-100), not 0-255.
  XCHAR* caption_fill = light ? NL("240,240,240,100") : NL("24,28,36,100");

  auto apply_caption = [&](UI_ELEMENT* element) -> void
    {
      if(!element) return;
      if(element->GetColor())
        {
          element->GetColor()->SetFromString(caption_fill);
          element->GetColor()->SetValid(true);
        }
      if(element->GetBackgroundColor())
        {
          element->GetBackgroundColor()->SetFromString(caption_fill);
          element->GetBackgroundColor()->SetValid(true);
        }
      element->SnapshotStyleVisual();
      element->SetMustReDraw(true);
    };

  auto apply_title = [&](UI_ELEMENT* element) -> void
    {
      if(!element) return;
      if(chrome->GetSkin() && chrome->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
        ((UI_SKINCANVAS*)chrome->GetSkin())->PrepareTextContentChange(element);
      if(element->GetColor())
        {
          // Authored #FFFFFFFF: write components (avoid CSV remap). Do not touch chrome SVG icons.
          if(light)
            {
              element->GetColor()->SetRed(40);
              element->GetColor()->SetGreen(44);
              element->GetColor()->SetBlue(52);
              element->GetColor()->SetAlpha(255);
            }
           else
            {
              element->GetColor()->SetRed(255);
              element->GetColor()->SetGreen(255);
              element->GetColor()->SetBlue(255);
              element->GetColor()->SetAlpha(255);
            }
          element->GetColor()->SetValid(true);
        }
      element->SnapshotStyleVisual();
      element->SetMustReDraw(true);
    };

  // Prefer role lookup (covers nested chrome title/caption), then walk as belt-and-suspenders.
  UI_ELEMENT* caption_el = chrome->Elements_Get(UI_ELEMENT_CHROMEROLE_CAPTION);
  UI_ELEMENT* title_el   = chrome->Elements_Get(UI_ELEMENT_CHROMEROLE_TITLE);
  if(!caption_el && !title_el) return false;

  apply_caption(caption_el);
  apply_title(title_el);

  std::function<void(UI_ELEMENT*)> walk;
  walk = [&](UI_ELEMENT* element) -> void
    {
      if(!element) return;

      switch(element->GetChromeRole())
        {
          case UI_ELEMENT_CHROMEROLE_CAPTION : apply_caption(element); break;
          case UI_ELEMENT_CHROMEROLE_TITLE   : apply_title(element);   break;
                                    default : element->SetMustReDraw(true); break;
        }

      if(element->GetComposeElements())
        {
          for(XDWORD c=0; c<element->GetComposeElements()->GetSize(); c++)
            walk(element->GetComposeElements()->Get(c));
        }
    };

  XVECTOR<UI_ELEMENT*>* elements = chrome->Elements_Get();
  if(elements)
    {
      for(XDWORD e=0; e<elements->GetSize(); e++)
        walk(elements->Get(e));
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::ApplyColorTheme_PatchStyleBag(UI_STYLE& style, bool light)
* @brief      Remaps baked Dark/Light RGB strings inside a style bag (CSS declarations / :root vars).
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::ApplyColorTheme_PatchStyleBag(UI_STYLE& style, bool light)
{
  XVECTOR<UI_STYLEPROPERTY*>* props = style.GetProperties();
  if(!props) return false;

  for(XDWORD i=0; i<props->GetSize(); i++)
    {
      UI_STYLEPROPERTY* prop = props->Get(i);
      if(!prop) continue;
      XSTRING& value = prop->GetValue();
      if(value.IsEmpty()) continue;

      // Bidirectional so Accept can toggle either way after a previous theme.
      if(light)
        {
          value.Replace(NL("24,28,36")    , NL("240,240,240"));
          value.Replace(NL("236,238,242") , NL("240,240,240")); // prior Light page
          value.Replace(NL("12,14,18")    , NL("250,250,252"));
          value.Replace(NL("64,72,84")    , NL("210,214,220")); // edit idle
          value.Replace(NL("8,10,12")     , NL("248,250,252")); // edit focus
          value.Replace(NL("70,80,95")    , NL("140,150,165"));
          value.Replace(NL("160,170,185") , NL("140,150,165")); // prior Light token
          value.Replace(NL("200,208,220") , NL("40,44,52"));
          value.Replace(NL("95,140,190,100") , NL("165,200,235,100")); // title-bar left
          value.Replace(NL("95,140,190,0")   , NL("165,200,235,0"));   // title-bar right (transparent)
          value.Replace(NL("95,140,190")     , NL("165,200,235"));     // title-bar RGB without alpha
          value.Replace(NL("155,190,225")    , NL("210,228,245"));     // prior opaque right
          value.Replace(NL("72,118,168")     , NL("165,200,235"));     // prior title-bar left
          value.Replace(NL("130,170,210")    , NL("210,228,245"));     // prior title-bar right
        }
       else
        {
          value.Replace(NL("240,240,240") , NL("24,28,36"));
          value.Replace(NL("236,238,242") , NL("24,28,36")); // prior Light page
          value.Replace(NL("250,250,252") , NL("12,14,18"));
          value.Replace(NL("210,214,220") , NL("64,72,84"));   // edit idle
          value.Replace(NL("248,250,252") , NL("8,10,12"));    // edit focus
          value.Replace(NL("140,150,165") , NL("70,80,95"));
          value.Replace(NL("160,170,185") , NL("70,80,95"));
          value.Replace(NL("40,44,52")    , NL("200,208,220"));
          value.Replace(NL("165,200,235,100") , NL("95,140,190,100")); // title-bar left
          value.Replace(NL("165,200,235,0")   , NL("95,140,190,0"));   // title-bar right (transparent)
          value.Replace(NL("165,200,235")     , NL("95,140,190"));     // title-bar RGB without alpha
          value.Replace(NL("210,228,245")     , NL("155,190,225"));    // prior opaque right
          value.Replace(NL("150,185,225")     , NL("95,140,190"));     // prior light left
          value.Replace(NL("195,220,240")     , NL("155,190,225"));    // prior light right
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::ApplyColorTheme_PatchStyleSheet(UI_STYLESHEET* sheet, bool light)
* @brief      Updates :root variables and every rule declaration to the active theme palette.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::ApplyColorTheme_PatchStyleSheet(UI_STYLESHEET* sheet, bool light)
{
  if(!sheet) return false;

  ApplyColorTheme_PatchStyleBag(sheet->Variables(), light);

  if(light)
    {
      sheet->Variables().Set(NL("--page-bg")        , NL("240,240,240"));
      sheet->Variables().Set(NL("--console-bg")     , NL("250,250,252"));
      sheet->Variables().Set(NL("--frame-line")     , NL("140,150,165"));
      sheet->Variables().Set(NL("--label-ink")      , NL("40,44,52"));
      sheet->Variables().Set(NL("--edit-idle-bg")   , NL("210,214,220"));
      sheet->Variables().Set(NL("--edit-focus-bg")  , NL("248,250,252"));
      sheet->Variables().Set(NL("--title-bar-left") , NL("165,200,235,100"));
      sheet->Variables().Set(NL("--title-bar-right"), NL("165,200,235,0"));
    }
   else
    {
      sheet->Variables().Set(NL("--page-bg")        , NL("24,28,36"));
      sheet->Variables().Set(NL("--console-bg")     , NL("12,14,18"));
      sheet->Variables().Set(NL("--frame-line")     , NL("70,80,95"));
      sheet->Variables().Set(NL("--label-ink")      , NL("200,208,220"));
      sheet->Variables().Set(NL("--edit-idle-bg")   , NL("64,72,84"));
      sheet->Variables().Set(NL("--edit-focus-bg")  , NL("8,10,12"));
      sheet->Variables().Set(NL("--title-bar-left") , NL("95,140,190,100"));
      sheet->Variables().Set(NL("--title-bar-right"), NL("95,140,190,0"));
    }

  XVECTOR<UI_CSSRULE*>* rules = sheet->Rules_GetAll();
  if(rules)
    {
      for(XDWORD r=0; r<rules->GetSize(); r++)
        {
          UI_CSSRULE* rule = rules->Get(r);
          if(rule) ApplyColorTheme_PatchStyleBag(rule->GetDeclarations(), light);
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::ApplyColorTheme_Element(UI_ELEMENT* element, bool light)
* @brief      Recursively applies page/console/frame/ink colors to one element subtree.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::ApplyColorTheme_Element(UI_ELEMENT* element, bool light)
{
  if(!element) return false;

  // Window-chrome roles (caption / title / min / max / close / icon / language) keep their own palette.
  if(element->GetChromeRole() != UI_ELEMENT_CHROMEROLE_NONE) return true;

  const UI_ELEMENT_TYPE type = element->GetType();

  // Geo tip keeps its own pastel plate / black ink (not Dark/Light chrome).
  if(type == UI_ELEMENT_TYPE_TOOLTIP) return true;

  // Icon faces (toolbar multioption/button + PNG/SVG brand art): never recolor or
  // SnapshotStyleVisual _ that replaced animation plates and hid the glyphs.
  if((type == UI_ELEMENT_TYPE_IMAGE)      ||
     (type == UI_ELEMENT_TYPE_ANIMATION)  ||
     (type == UI_ELEMENT_TYPE_BUTTON)     ||
     (type == UI_ELEMENT_TYPE_MULTIOPTION))
    {
      if(element->GetComposeElements())
        {
          for(XDWORD c=0; c<element->GetComposeElements()->GetSize(); c++)
            ApplyColorTheme_Element(element->GetComposeElements()->Get(c), light);
        }
      return true;
    }

  // CSV 4th field is alpha PERCENT (0-100).
  XCHAR* page_bg    = light ? NL("240,240,240,100") : NL("24,28,36,100");
  XCHAR* console_bg = light ? NL("250,250,252,100") : NL("12,14,18,100");
  XCHAR* frame_line = light ? NL("140,150,165,100") : NL("70,80,95,100");
  XCHAR* edit_idle  = light ? NL("210,214,220,100") : NL("64,72,84,100");
  XCHAR* edit_focus = light ? NL("248,250,252,100") : NL("8,10,12,100");

  auto rgb_eq = [](UI_COLOR* c, XBYTE r, XBYTE g, XBYTE b) -> bool
    {
      if(!c) return false;
      return (c->GetRed() == r) && (c->GetGreen() == g) && (c->GetBlue() == b);
    };

  // Only remap colors that already belong to the Dark/Light token set. Leaves white chrome
  // titles, black caption fills, accent inks, and non-theme button washes alone.
  auto is_theme_ink = [&](UI_COLOR* c) -> bool
    {
      if(!c) return false;
      if(rgb_eq(c, 200, 208, 220) || rgb_eq(c, 40, 44, 52)) return true;
      // Named label_ink can drift a few LSB after style snapshots _ treat near-tokens as theme ink.
      const int r = (int)c->GetRed();
      const int g = (int)c->GetGreen();
      const int b = (int)c->GetBlue();
      const int lum = r + g + b;
      const bool neutral = (abs(r - g) <= 16) && (abs(g - b) <= 16);
      return neutral && ((lum >= 560 && lum <= 680) || (lum >= 100 && lum <= 180));
    };
  auto is_theme_frame = [&](UI_COLOR* c) -> bool
    {
      return rgb_eq(c, 70, 80, 95) || rgb_eq(c, 160, 170, 185) || rgb_eq(c, 140, 150, 165);
    };
  auto is_theme_page = [&](UI_COLOR* c) -> bool
    {
      return rgb_eq(c, 24, 28, 36) || rgb_eq(c, 240, 240, 240) || rgb_eq(c, 236, 238, 242);
    };
  auto is_theme_console = [&](UI_COLOR* c) -> bool
    {
      return rgb_eq(c, 12, 14, 18) || rgb_eq(c, 250, 250, 252);
    };
  auto is_theme_edit_idle = [&](UI_COLOR* c) -> bool
    {
      return rgb_eq(c, 64, 72, 84) || rgb_eq(c, 210, 214, 220) || rgb_eq(c, 48, 54, 64) || rgb_eq(c, 220, 224, 230);
    };
  auto is_theme_edit_focus = [&](UI_COLOR* c) -> bool
    {
      return rgb_eq(c, 8, 10, 12) || rgb_eq(c, 248, 250, 252);
    };
  auto is_theme_title_bar = [&](UI_COLOR* c) -> bool
    {
      return rgb_eq(c, 95, 140, 190) || rgb_eq(c, 165, 200, 235) ||
             rgb_eq(c, 72, 118, 168) || rgb_eq(c, 150, 185, 225);
    };

  bool changed = false;

  // Toolbar legends + other label_ink texts: write components (PNG/SVG faces are never touched above).
  if(element->IsColorSet() && element->GetColor() && is_theme_ink(element->GetColor()))
    {
      UI_COLOR* ink = element->GetColor();
      if(type == UI_ELEMENT_TYPE_TEXT)
        {
          UI_LAYOUT* lay = element->GetLayout();
          if(lay && lay->GetSkin() && lay->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
            ((UI_SKINCANVAS*)lay->GetSkin())->PrepareTextContentChange(element);
        }
      if(light)
        {
          ink->SetRed(40); ink->SetGreen(44); ink->SetBlue(52); ink->SetAlpha(255);
        }
       else
        {
          ink->SetRed(200); ink->SetGreen(208); ink->SetBlue(220); ink->SetAlpha(255);
        }
      ink->SetValid(true);
      changed = true;
    }

  if(element->IsBorderColorSet() && element->GetBorderColor() && is_theme_frame(element->GetBorderColor()))
    {
      element->GetBorderColor()->SetFromString(frame_line);
      element->GetBorderColor()->SetValid(true);
      changed = true;
    }

  if(element->IsBackgroundColorSet() && element->GetBackgroundColor() &&
     (element->GetBackgroundColor()->GetAlpha() > 0))
    {
      UI_COLOR* bg = element->GetBackgroundColor();
      const bool panel = ((type == UI_ELEMENT_TYPE_CONSOLE) ||
                          (type == UI_ELEMENT_TYPE_TREE) ||
                          (type == UI_ELEMENT_TYPE_PROPERTYLIST));

      if(panel || is_theme_console(bg))
        {
          bg->SetFromString(console_bg);
          bg->SetValid(true);
          changed = true;
        }
       else if(is_theme_page(bg))
        {
          bg->SetFromString(page_bg);
          bg->SetValid(true);
          changed = true;
        }
       else if(((type == UI_ELEMENT_TYPE_EDITTEXT) || (type == UI_ELEMENT_TYPE_COMBO) ||
                (type == UI_ELEMENT_TYPE_MENU) || (type == UI_ELEMENT_TYPE_OPTION)) &&
               (is_theme_edit_idle(bg) || is_theme_edit_focus(bg)))
        {
          // Keep focus/idle roles across Dark_Light; :selected reapply will pick the live one.
          // COMBO is an EditText subclass with its own type _ Puerto UDP/UART must remap too.
          // MENU/OPTION share the edit idle plate (combo dropdowns created before theme remap).
          const bool focused = element->IsSelected();
          const bool popup   = ((type == UI_ELEMENT_TYPE_MENU) || (type == UI_ELEMENT_TYPE_OPTION));
          bg->SetFromString((focused && !popup) ? edit_focus : edit_idle);
          bg->SetValid(true);
          changed = true;
        }
       else if((type == UI_ELEMENT_TYPE_TEXT) && is_theme_title_bar(bg))
        {
          bg->SetFromString(light ? NL("165,200,235,100") : NL("95,140,190,100")); // plate start (end is transparent via style)
          bg->SetValid(true);
          changed = true;
        }
    }

  if(element->GetComputedStyle())
    {
      ApplyColorTheme_PatchStyleBag(*element->GetComputedStyle(), light);
    }

  if(changed)
    {
      // Pseudo-class restyles restore from this snapshot _ only refresh when we actually wrote colors.
      element->SnapshotStyleVisual();
      element->SetMustReDraw(true);
    }

  if(element->GetComposeElements())
    {
      for(XDWORD c=0; c<element->GetComposeElements()->GetSize(); c++)
        {
          ApplyColorTheme_Element(element->GetComposeElements()->Get(c), light);
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::UserInterface_ElementSelected(UI_ELEMENT* element)
* @brief      Processes the selected user interface element.
* @ingroup    UTILITIES
*
* @param[in]  element : User interface element to process.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::UserInterface_ElementSelected(UI_ELEMENT* element)
{
  if(!element) return false;

  // Custom chrome caption buttons (defaultwindowschromes.zip). Role may be on the
  // multioption or on the pressed button child _ walk fathers until a chrome role hits.
  {
    UI_ELEMENT* chrome_el = element;
    while(chrome_el)
      {
        switch(chrome_el->GetChromeRole())
          {
            case UI_ELEMENT_CHROMEROLE_MINIMIZE :
                                                  #ifdef ANDROID
                                                  // XTM Android: minimize stays visible but deactivated; ignore if hit.
                                                  return true;
                                                  #else
                                                  if(GetMainScreen()) GetMainScreen()->Minimize(true);
                                                  return true;
                                                  #endif

            case UI_ELEMENT_CHROMEROLE_LANGUAGE :
                                                  #ifdef XTRANSLATION_ACTIVE
                                                  if(GEN_XTRANSLATION.IsInitialized() && GEN_XTRANSLATION.SetActual_Next())
                                                    {
                                                      GEN_USERINTERFACE.Layouts_ApplyTranslations();
                                                      UserInterface_AfterLanguageChange();
                                                      #ifdef APPFLOW_CFG_GENERAL_ACTIVE
                                                      APPFLOW_CFG.Language_PersistActual();
                                                      #endif
                                                    }
                                                  #endif
                                                  return true;

            case UI_ELEMENT_CHROMEROLE_MAXIMIZE :
                                                  #ifdef ANDROID
                                                  // XTM Android: maximize stays visible but deactivated; ignore if hit.
                                                  return true;
                                                  #else
                                                  if(GetMainScreen())
                                                    {
                                                      // Toggle grow _ restore (same contract as UI_System / GraphicsFormats).
                                                      if(GetMainScreen()->IsClientSizeAtMaximum())
                                                            GetMainScreen()->Maximize(false);
                                                       else GetMainScreen()->Maximize(true);
                                                    }
                                                  return true;
                                                  #endif

            case UI_ELEMENT_CHROMEROLE_CLOSE    : PersistScreenGeometryToCFG();
                                                  screen_geometry_persisted = true;
                                                  SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                                                  return true;

            case UI_ELEMENT_CHROMEROLE_NONE     : chrome_el = chrome_el->GetFather();
                                                  continue;

            default                            : return true;   // other chrome roles consumed
          }
      }
  }

  XSTRING* name = element->GetName();
  if(!name) return false;

  // Config / Filters / About modals.
  if(form_cfg.HandleElementSelected(element)) return true;
  if(form_filters.HandleElementSelected(element)) return true;
  if(form_about.HandleElementSelected(element)) return true;
  if(form_dyndns.HandleElementSelected(element)) return true;
  if(gui_console.HandleElementSelected(element)) return true;

  if(!name->Compare(NL("stop-btn"), true))
    {
      Toolbar_SetWorkingMode(false);
      OpStatus_Log(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_WORKINGMODE_OFF_PAUSED);
      // Press peel InvalidateOverlapping drops neighbour Anim/Option caches → glass PNG stacks.
      Toolbar_PreserveBubbles();
      Toolbar_ReseedBubbles();
      return true;
    }

  if(!name->Compare(NL("run-btn"), true))
    {
      Toolbar_SetWorkingMode(true);
      OpStatus_Log(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_WORKINGMODE_ON);
      Toolbar_PreserveBubbles();
      Toolbar_ReseedBubbles();
      return true;
    }

  if(!name->Compare(NL("clear-btn"), true))
    {
      origins.ClearSelectedHistory();
      OpStatus_Log(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_CLEAR_CONSOLE);
      Toolbar_PreserveBubbles();
      Toolbar_ReseedBubbles();
      return true;
    }

  if(!name->Compare(NL("delstatus-btn"), true))
    {
      origins.ClearSelectedStatus();
      OpStatus_Log(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_DEL_VAR_STATUS);
      Toolbar_PreserveBubbles();
      Toolbar_ReseedBubbles();
      return true;
    }

  if(!name->Compare(NL("save-btn"), true))
    {
      XSTRING save_name;
      if(!origins.GetSelectedSaveFileName(save_name) || save_name.IsEmpty())
        {
          OpStatus_Log(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_OPSTATUS_SAVE_CONSOLE_ERR);
          if(element) element->SetSelected(false);
          Toolbar_PreserveBubbles();
          Toolbar_ReseedBubbles();
          return true;
        }

      // Arm modal like About (no nested Flush). Hold a few idle frames, then save + Hide.
      if(!form_save.Show(save_name.Get()))
        {
          OpStatus_Log(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_OPSTATUS_SAVE_CONSOLE_ERR);
          if(element) element->SetSelected(false);
          Toolbar_PreserveBubbles();
          Toolbar_ReseedBubbles();
          return true;
        }
      save_pending_name = save_name;
      save_hold_frames  = 4;   // ~4 presents so the dialog is visible before I/O
      save_pending      = true;
      if(element) element->SetSelected(false);
      return true;
    }

  if(!name->Compare(NL("exit-btn"), true))
    {
      // Same contract as custom chrome CLOSE (X).
      PersistScreenGeometryToCFG();
      screen_geometry_persisted = true;
      SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
      return true;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::UserInterface_ChangeLiteralText(UI_ELEMENT_TEXT* element_text, XSTRING* maskvalue, XSTRING* maskresolved)
* @brief      Resolves a user interface literal text.
* @ingroup    UTILITIES
*
* @param[in]  element_text : Text element that contains the literal to resolve.
* @param[in]  maskvalue : Mask value to resolve.
* @param[in]  maskresolved : Resolved mask output value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::UserInterface_ChangeLiteralText(UI_ELEMENT_TEXT* element_text, XSTRING* maskvalue, XSTRING* maskresolved)
{
  if(!element_text)   return false;
  if(!maskvalue)      return false;
  if(!maskresolved)   return false;

  if(!maskvalue->Compare(NL("TITLE"), true))
    {
      maskresolved->Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_LAYOUT_TITLE));
    }

  if(!maskvalue->Compare(NL("BTN_STOP"), true))
    {
      maskresolved->Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_BTN_STOP));
    }

  if(!maskvalue->Compare(NL("BTN_RUN"), true))
    {
      maskresolved->Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_BTN_RUN));
    }

  if(!maskvalue->Compare(NL("BTN_CLEAR"), true))
    {
      maskresolved->Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_BTN_CLEAR));
    }

  if(!maskvalue->Compare(NL("BTN_DELSTATUS"), true))
    {
      maskresolved->Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_BTN_DELSTATUS));
    }

  if(!maskvalue->Compare(NL("BTN_DYNDNS"), true))
    {
      maskresolved->Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_BTN_DYNDNS));
    }

  if(!maskvalue->Compare(NL("BTN_SAVE"), true))
    {
      maskresolved->Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_BTN_SAVE));
    }

  if(!maskvalue->Compare(NL("BTN_FILTER"), true))
    {
      maskresolved->Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_BTN_FILTER));
    }

  if(!maskvalue->Compare(NL("BTN_CONFIG"), true))
    {
      maskresolved->Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_BTN_CONFIG));
    }

  if(!maskvalue->Compare(NL("BTN_EXIT"), true))
    {
      maskresolved->Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_BTN_EXIT));
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR::UserInterface_CFGChromes(GRPSCREEN* screen)
* @brief      Configures GEN custom / native window chromes.
* @ingroup    UTILITIES
*
* @param[in]  screen : Screen that receives the chromes configuration.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR::UserInterface_CFGChromes(GRPSCREEN* screen)
{
  if(!screen) return false;

  GRPSCREENCFGCHROMES cfgchromes;

  #ifdef GRP_SCREEN_CUSTOMCHROMES_ACTIVE

  // Default bundle: ui_layouts/defaultwindowschromes.zip (layout name "chrome").
  // Auto-hide off: caption stays visible (no automatic hide / unhide cycle).
  cfgchromes.SetCustomAutoHide(0);

  // 1px client focus frame while the window has mouse/keyboard focus.
  // Temporary probe: same red for Light and Dark (20% less intensity than pure red).
  cfgchromes.SetFocusFrameActive(true);
  cfgchromes.SetFocusFrameColorLight(204, 0, 0, 255);
  cfgchromes.SetFocusFrameColorDark(204, 0, 0, 255);

  {
    XTRACEMONITOR_CFG& cfgtheme = XTRACEMONITOR_CFG::GetInstance(false);
    const bool light = (cfgtheme.ResolveColorTheme(cfgtheme.GetColorTheme()) == XTRACEMONITOR_CFG_COLORTHEME_LIGHT);
    cfgchromes.ApplyFocusFrameTheme(light);
  }

  #else

  cfgchromes.SetNativeCaptionActive(true);
  cfgchromes.SetNativeIconActive(false);
  cfgchromes.SetNativeTitleActive(true);
  cfgchromes.SetNativeMinimizeActive(true);
  cfgchromes.SetNativeMaximizeActive(false);
  cfgchromes.SetNativeCloseActive(true);

  #endif

  #ifdef ANDROID
  // Fixed to device max size: no resize grip / maximize affordance on Android.
  cfgchromes.SetResizeActive(false);
  #else
  cfgchromes.SetResizeActive(true);
  #endif

  screen->SetCFGChromes(cfgchromes);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XTRACEMONITOR::HandleEvent_UserInterface(UI_XEVENT* event)
* @brief      Handles user interface events.
* @note       INTERNAL
* @ingroup    UTILITIES
*
* @param[in]  event : Event information to process.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void XTRACEMONITOR::HandleEvent_UserInterface(UI_XEVENT* event)
{
  switch(event->GetEventType())
    {
      case UI_XEVENT_TYPE_OUTPUT_SELECTED        : { UI_ELEMENT* element = event->GetElement();
                                                     if(element)
                                                       {
                                                         UserInterface_ElementSelected(element);
                                                       }
                                                   }
                                                   break;

      case UI_XEVENT_TYPE_OUTPUT_TEXTTOCHANGE    : { UI_ELEMENT_TEXT* element_text = (UI_ELEMENT_TEXT*)event->GetElement();

                                                     UserInterface_ChangeLiteralText(element_text, event->GetMaskTextValue(), event->GetMaskTextResolved());
                                                   }
                                                   break;

      case UI_XEVENT_TYPE_OUTPUT_CHANGECONTENTS  : { UI_ELEMENT* element = event->GetElement();
                                                     if(element)
                                                       {
                                                         form_cfg.HandleElementChangeContents(element);
                                                       }
                                                   }
                                                   break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XTRACEMONITOR::HandleEvent_Graphics(GRPXEVENT* event)
* @brief      Handles graphics events.
* @ingroup    UTILITIES
*
* @param[in]  event : Event information to process.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void XTRACEMONITOR::HandleEvent_Graphics(GRPXEVENT* event)
{
  switch(event->GetEventType())
    {
      case GRPXEVENT_TYPE_SCREEN_CREATING         : { GRPSCREEN* screen  = event->GetScreen();
                                                      if(!screen) break;

                                                      Ini_Graphics(screen);
                                                    }
                                                    break;

      case GRPXEVENT_TYPE_SCREEN_CANVASCREATING   : { GRPSCREEN* screen  = event->GetScreen();
                                                      if(!screen) break;

                                                      Ini_Canvas(screen);
                                                    }
                                                    break;

      case GRPXEVENT_TYPE_SCREEN_CHANGESIZE       : { GRPSCREEN* screen = event->GetScreen();
                                                      if(!screen) break;

                                                      // Geometry only. UpdateSize already PutBackground and will
                                                      // SetToRedraw + Update after this observer returns. A compose
                                                      // wipe here raced Overlay_ClearSuppressedContentDirt and left
                                                      // toolbar/panels blank after maximize/extend.
                                                      Layout_ApplyFlexibleResize(false);
                                                      resize_recover_frames = 3;
                                                    }
                                                    break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XTRACEMONITOR::HandleEvent(XEVENT* xevent)
* @brief      Handles an event.
* @ingroup    UTILITIES
*
* @param[in]  xevent : Event information to process.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void XTRACEMONITOR::HandleEvent(XEVENT* xevent)
{
  if(!xevent) return;

  switch(xevent->GetEventFamily())
    {
      case XEVENT_TYPE_GRAPHICS                   : { GRPXEVENT* event = (GRPXEVENT*)xevent;
                                                      if(!event) return;

                                                      HandleEvent_Graphics(event);
                                                    }
                                                    break;

      case XEVENT_TYPE_USERINTERFACE              : { UI_XEVENT* event = (UI_XEVENT*)xevent;
                                                      if(!event) return;

                                                      HandleEvent_UserInterface(event);
                                                    }
                                                    break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XTRACEMONITOR::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    UTILITIES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void XTRACEMONITOR::Clean()
{
  xtimer                 = NULL;
  cursor                 = NULL;
  opstatus_form          = NULL;
  opstatus_text          = NULL;
  opstatus_count         = 0;
  opstatus_foot_y        = 0.0f;
  opstatus_last_baseline = 0.0f;
  opstatus_line_h        = 0.0f;
  brand_monitor             = NULL;
  brand_repair_frames       = 0;
  netstatus_form            = NULL;
  netstatus_led             = NULL;
  netstatus_state           = NULL;
  netstatus_ip              = NULL;
  netstatus_udp             = NULL;
  netstatus_timer           = NULL;
  netstatus_haveinternet    = false;
  netstatus_prev_l          = 0.0;
  netstatus_prev_t          = 0.0;
  netstatus_prev_r          = 0.0;
  netstatus_prev_b          = 0.0;
  netstatus_prev_valid      = false;
  netstatus_ghost_l         = 0.0;
  netstatus_ghost_t         = 0.0;
  netstatus_ghost_r         = 0.0;
  netstatus_ghost_b         = 0.0;
  netstatus_ghost_frames    = 0;
  netstatus_repair_frames   = 0;
  sat_count                 = 0;
  sat_head                  = 0;
  sat_prev_pushed           = 0;
  sat_prev_fed              = 0;
  sat_prev_dropped          = 0;
  sat_have_prev             = false;
  sat_l                     = 0.0;
  sat_t                     = 0.0;
  sat_r                     = 0.0;
  sat_b                     = 0.0;
  sat_geom_valid            = false;
  sat_dirty                 = false;
  sat_repair_frames         = 0;
  sat_last_in               = 0.0f;
  sat_last_fed              = 0.0f;
  sat_last_drop             = 0.0f;
  sat_last_queue_pct        = 0.0f;
  layout_applied_w          = 0;
  layout_applied_h          = 0;
  resize_recover_frames     = 0;
  opstatus_expanded         = false;
  opstatus_prevpressed      = false;
  opstatus_click_armed      = false;
  opstatus_click_timer      = NULL;
  workingmode               = true;
  chrome_theme_dirty        = false;
  exitapp                   = false;
  save_pending              = false;
  save_writing              = false;
  save_hold_frames          = 0;
  save_pending_name.Empty();
  screen_geometry_persisted = false;
  showaboutboot_pending     = false;

  for(int c=0; c<XTRACEMONITOR_BUTTON_MAX; c++)
    {
      button[c] = NULL;
    }
}
