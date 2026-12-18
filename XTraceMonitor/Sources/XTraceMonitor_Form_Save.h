/**-------------------------------------------------------------------------------------------------------------------
*
* @file       XTraceMonitor_Form_Save.h
*
* @class      XTRACEMONITOR_FORM_SAVE
* @brief      Save-progress modal + async disk write (UI stays pumping while the worker writes).
* @ingroup    UTILITIES
*
* @copyright  EndoraSoft. All rights reserved.
*
*---------------------------------------------------------------------------------------------------------------------*/

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XString.h"
#include "XVector.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define XTRACEMONITOR_SAVEMODAL_W                       600.0
#define XTRACEMONITOR_SAVEMODAL_H                       160.0

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XTRACEMONITOR;
class UI_ELEMENT;
class UI_ELEMENT_FORM;
class UI_ELEMENT_TEXT;
class XTHREADCOLLECTED;

class XTRACEMONITOR_FORM_SAVE
{
  public:
                                    XTRACEMONITOR_FORM_SAVE                 ();
    virtual                        ~XTRACEMONITOR_FORM_SAVE                 ();

    bool                            SetOwner                                (XTRACEMONITOR* owner);

    bool                            Resolve                                 ();
    bool                            ApplyGeometry                           ();
    bool                            Show                                    (XCHAR* filename);
    bool                            Hide                                    ();
    bool                            IsVisible                               ();

    bool                            BeginAsyncSave                          ();
    bool                            IsAsyncSaveRunning                      ();
    bool                            PollAsyncSave                           (bool& ok, XSTRING& saved_name);
    bool                            CancelAsyncSave                         ();

  private:

    bool                            InvalidateLayoutBackground              ();
    static void                     ThreadFunction                          (void* data);
    void                            Clean                                   ();

    XTRACEMONITOR*                  owner;

    UI_ELEMENT_FORM*                save_modal;
    UI_ELEMENT_TEXT*                save_modal_title;
    UI_ELEMENT_TEXT*                save_modal_body;

    XTHREADCOLLECTED*               thread;
    XVECTOR<XSTRING*>               job_lines;
    XSTRING                         job_filename;
    volatile bool                   job_running;
    volatile bool                   job_finished;
    volatile bool                   job_ok;
};



/*---- INLINE FUNCTIONS ----------------------------------------------------------------------------------------------*/
