/**-------------------------------------------------------------------------------------------------------------------
*
* @file       XTraceMonitor_Form_Save.cpp
*
* @class      XTRACEMONITOR_FORM_SAVE
* @brief      Save-progress modal + async disk write (UI stays pumping while the worker writes).
* @ingroup    UTILITIES
*
* @copyright  EndoraSoft. All rights reserved.
*
*---------------------------------------------------------------------------------------------------------------------*/

/*---- PRECOMPILATION CONTROL ----------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XTraceMonitor_Form_Save.h"

#include "GRPScreen.h"

#include "UI_Element.h"
#include "UI_Element_Form.h"
#include "UI_Element_Text.h"
#include "UI_Layout.h"
#include "UI_Skin.h"
#include "UI_Manager.h"

#include "XTranslation.h"
#include "XThreadCollected.h"

#include "XTraceMonitor.h"
#include "XTraceMonitor_TranslateID.h"

#include "XMemory_Control.h"

/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XTRACEMONITOR_FORM_SAVE::XTRACEMONITOR_FORM_SAVE()
* @brief      Constructor
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
XTRACEMONITOR_FORM_SAVE::XTRACEMONITOR_FORM_SAVE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XTRACEMONITOR_FORM_SAVE::~XTRACEMONITOR_FORM_SAVE()
* @brief      Destructor
* @note       VIRTUAL
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
XTRACEMONITOR_FORM_SAVE::~XTRACEMONITOR_FORM_SAVE()
{
  CancelAsyncSave();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR_FORM_SAVE::SetOwner(XTRACEMONITOR* owner)
* @brief      Binds the form helper to the application instance.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR_FORM_SAVE::SetOwner(XTRACEMONITOR* owner)
{
  this->owner = owner;
  return (this->owner != NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR_FORM_SAVE::Resolve()
* @brief      Resolves save-progress modal elements.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR_FORM_SAVE::Resolve()
{
  save_modal = (UI_ELEMENT_FORM*)GEN_USERINTERFACE.Element_Get(NL("save_modal"), UI_ELEMENT_TYPE_FORM);
  if(!save_modal) return false;

  save_modal_title = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("save_modal_title"), UI_ELEMENT_TYPE_TEXT);
  save_modal_body  = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("save_modal_body") , UI_ELEMENT_TYPE_TEXT);
  if(!save_modal_title || !save_modal_body) return false;

  // Same as About: secondary layout must not Clear the shared canvas under the dialog.
  InvalidateLayoutBackground();

  save_modal->SetVisible(false);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR_FORM_SAVE::InvalidateLayoutBackground()
* @brief      Keeps the save_modal layout page-fill invalid (ApplyColorTheme re-enables it).
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR_FORM_SAVE::InvalidateLayoutBackground()
{
  UI_LAYOUT* modal_layout = GEN_USERINTERFACE.Layouts_Get(NL("save_modal"));
  if(modal_layout && modal_layout->GetBackground() && modal_layout->GetBackground()->GetColor())
    {
      modal_layout->GetBackground()->GetColor()->SetValid(false);
      return true;
    }
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR_FORM_SAVE::ApplyGeometry()
* @brief      Centers the save-progress modal and lays out title + body.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR_FORM_SAVE::ApplyGeometry()
{
  if(!owner || !save_modal) return false;

  GRPSCREEN* screen = owner->GetMainScreen();
  if(!screen) return false;

  double screen_w = (double)screen->GetWidth();
  double screen_h = (double)screen->GetHeight();
  if((screen_w < 1.0) || (screen_h < 1.0)) return false;

  const double modal_w = XTRACEMONITOR_SAVEMODAL_W;
  const double modal_h = XTRACEMONITOR_SAVEMODAL_H;
  double modal_x = (screen_w - modal_w) * 0.5;
  double modal_y = (screen_h + modal_h) * 0.5;

  save_modal->SetXPosition(modal_x);
  save_modal->SetYPosition(modal_y);
  if(save_modal->GetBoundaryLine())
    {
      save_modal->GetBoundaryLine()->x      = modal_x;
      save_modal->GetBoundaryLine()->y      = modal_y;
      save_modal->GetBoundaryLine()->width  = modal_w;
      save_modal->GetBoundaryLine()->height = modal_h;
    }
  save_modal->SetIntrinsicWidth(modal_w);
  save_modal->SetIntrinsicHeight(modal_h);

  UI_BOUNDARYLINE* vis = save_modal->GetVisibleRect();
  if(vis)
    {
      vis->x      = modal_x;
      vis->y      = modal_y;
      vis->width  = modal_w;
      vis->height = modal_h;
    }

  // Same absolute placement as About: local bottom-left inside the form → screen abs.
  // Do NOT CalculeBoundaryLine the modal root — that rewrites the centered abs box.
  auto place_child = [](UI_ELEMENT* el, double local_x, double local_y, double w, double h)
    {
      if(!el || !el->GetBoundaryLine()) return;
      el->GetBoundaryLine()->x      = local_x;
      el->GetBoundaryLine()->y      = local_y;
      el->GetBoundaryLine()->width  = w;
      el->GetBoundaryLine()->height = h;
      el->SetIntrinsicWidth(w);
      el->SetIntrinsicHeight(h);

      UI_ELEMENT* father = el->GetFather();
      double      abs_x  = local_x;
      double      abs_y  = local_y;
      if(father)
        {
          abs_x = father->GetXPosition() + local_x;
          abs_y = father->GetYPosition() - local_y;
        }
      el->SetXPosition(abs_x);
      el->SetYPosition(abs_y);
    };

  place_child(save_modal_title, 16.0, modal_h - 44.0, modal_w - 32.0, 28.0);
  place_child(save_modal_body , 24.0, 40.0          , modal_w - 48.0, 60.0);

  UI_LAYOUT* layout = GEN_USERINTERFACE.Element_GetLayout(save_modal);
  UI_SKIN*   skin   = layout ? layout->GetSkin() : NULL;
  if(skin)
    {
      if(save_modal_title) skin->CalculeBoundaryLine_AllElements(save_modal_title, true);
      if(save_modal_body)  skin->CalculeBoundaryLine_AllElements(save_modal_body , true);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR_FORM_SAVE::Show(XCHAR* filename)
* @brief      Opens the progress modal with the target file name (idle DrawFrame presents it).
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR_FORM_SAVE::Show(XCHAR* filename)
{
  if(!owner || !save_modal || !filename || !filename[0]) return false;

  if(owner->form_cfg.IsVisible())     owner->form_cfg.Show(false);
  if(owner->form_filters.IsVisible()) owner->form_filters.Show(false);
  if(owner->form_about.IsVisible())   owner->form_about.Show(false);
  if(owner->form_dyndns.IsVisible())  owner->form_dyndns.Show(false);

  // ApplyColorTheme re-validates secondary layout page fills — keep ours from clearing the canvas.
  InvalidateLayoutBackground();

  if(save_modal_title && save_modal_title->GetText())
    {
      save_modal_title->GetText()->Set(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_SAVE_MODAL_TITLE));
      save_modal_title->SetMustReDraw(true);
    }

  if(save_modal_body && save_modal_body->GetText())
    {
      XSTRING body;
      body.Format(TL(XTRACEMONITOR_TRANSLATEID_XTRACEMONITOR_SAVE_MODAL_BODY), filename);
      save_modal_body->GetText()->Set(body.Get());
      save_modal_body->SetMustReDraw(true);
    }

  if(!ApplyGeometry()) return false;

  // Match About/CFG/Filters: arm modal for the next idle DrawFrame — never nest Flush here
  // (SelectElement → nested DrawFrame peels toolbar legends and often skips a clean modal present).
  GEN_USERINTERFACE.SetPreselectElement();
  save_modal->SetVisible(true);
  save_modal->SetMustReDraw(true);
  GEN_USERINTERFACE.Element_SetModal(save_modal);
  GEN_USERINTERFACE.ModalLayer_Invalidate();
  GEN_USERINTERFACE.Elements_SetToRedraw();
  owner->Toolbar_PreserveBubbles();
  owner->Toolbar_ReseedBubbles();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR_FORM_SAVE::Hide()
* @brief      Closes the progress modal and restores the page underlay + toolbar bubbles.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR_FORM_SAVE::Hide()
{
  if(!owner || !save_modal) return false;

  InvalidateLayoutBackground();

  GEN_USERINTERFACE.Element_SetModal(NULL);
  GEN_USERINTERFACE.ModalLayer_Invalidate();
  save_modal->SetVisible(false);

  // Same restore path as About/CFG: page wipe + reseed; idle DrawFrame redraws legends.
  GEN_USERINTERFACE.Layout_PutBackground();
  GEN_USERINTERFACE.Elements_SetToRedraw();
  owner->Toolbar_PreserveBubbles();
  owner->Toolbar_ReseedBubbles();
  owner->InternetStatus_Update(true);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR_FORM_SAVE::IsVisible()
* @brief      True when the save-progress modal is visible.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR_FORM_SAVE::IsVisible()
{
  return (save_modal && save_modal->IsVisible());
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR_FORM_SAVE::BeginAsyncSave()
* @brief      Snapshots console on the UI thread and writes the file on a worker thread.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR_FORM_SAVE::BeginAsyncSave()
{
  if(!owner) return false;
  if(job_running) return false;

  CancelAsyncSave();

  job_filename.Empty();
  job_ok       = false;
  job_finished = false;

  if(!owner->origins.CaptureSelectedConsoleSave(job_lines, job_filename) || job_filename.IsEmpty())
    {
      XTRACEMONITOR_ORIGINS::FreeCapturedConsoleSave(job_lines);
      return false;
    }

  thread = CREATEXTHREAD(XTHREADGROUPID_APPOWNER, NL("XTRACEMONITOR_SAVE"), ThreadFunction, this);
  if(!thread)
    {
      XTRACEMONITOR_ORIGINS::FreeCapturedConsoleSave(job_lines);
      return false;
    }

  thread->SetPriority(XTHREADPRIORITY_NORMAL);
  job_running = true;
  if(!thread->Ini())
    {
      DELETEXTHREAD(XTHREADGROUPID_APPOWNER, thread);
      thread = NULL;
      job_running = false;
      XTRACEMONITOR_ORIGINS::FreeCapturedConsoleSave(job_lines);
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR_FORM_SAVE::IsAsyncSaveRunning()
* @brief      True while the save worker is alive.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR_FORM_SAVE::IsAsyncSaveRunning()
{
  return job_running && !job_finished;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR_FORM_SAVE::PollAsyncSave(bool& ok, XSTRING& saved_name)
* @brief      UI-thread poll: true once when the worker has finished (cleans up the thread).
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR_FORM_SAVE::PollAsyncSave(bool& ok, XSTRING& saved_name)
{
  ok = false;
  saved_name.Empty();
  if(!job_running) return false;
  if(!job_finished) return false;

  ok = job_ok;
  saved_name = job_filename;

  if(thread)
    {
      thread->End();
      DELETEXTHREAD(XTHREADGROUPID_APPOWNER, thread);
      thread = NULL;
    }

  XTRACEMONITOR_ORIGINS::FreeCapturedConsoleSave(job_lines);
  job_filename.Empty();
  job_running  = false;
  job_finished = false;
  job_ok       = false;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XTRACEMONITOR_FORM_SAVE::CancelAsyncSave()
* @brief      Joins/destroys any in-flight save worker and frees the snapshot.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool XTRACEMONITOR_FORM_SAVE::CancelAsyncSave()
{
  if(thread)
    {
      thread->End();
      DELETEXTHREAD(XTHREADGROUPID_APPOWNER, thread);
      thread = NULL;
    }

  XTRACEMONITOR_ORIGINS::FreeCapturedConsoleSave(job_lines);
  job_filename.Empty();
  job_running  = false;
  job_finished = false;
  job_ok       = false;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XTRACEMONITOR_FORM_SAVE::ThreadFunction(void* data)
* @brief      Worker entry: writes the captured lines to disk.
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
void XTRACEMONITOR_FORM_SAVE::ThreadFunction(void* data)
{
  XTRACEMONITOR_FORM_SAVE* self = (XTRACEMONITOR_FORM_SAVE*)data;
  if(!self) return;

  if(self->job_finished) return;

  self->job_ok = false;
  if(self->owner)
    {
      self->job_ok = self->owner->origins.WriteCapturedConsoleSave(self->job_lines, self->job_filename);
    }

  self->job_finished = true;
  if(self->thread) self->thread->Exit();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XTRACEMONITOR_FORM_SAVE::Clean()
* @brief      Initializes members.
* @note       INTERNAL
* @ingroup    UTILITIES
*
*---------------------------------------------------------------------------------------------------------------------*/
void XTRACEMONITOR_FORM_SAVE::Clean()
{
  owner            = NULL;
  save_modal       = NULL;
  save_modal_title = NULL;
  save_modal_body  = NULL;
  thread           = NULL;
  job_running      = false;
  job_finished     = false;
  job_ok           = false;
}
