/*
 * KemiCAD: external auto-route tool.
 *
 * Exports the board to Specctra DSN, runs the external router (Freerouting, located through
 * KEMICAD_JAVA / KEMICAD_FREEROUTING_JAR or <install>/share/kemicad/autoroute/), and imports
 * the resulting session.
 *
 * Copyright (C) 2026 Shenzhen Newlink Software Co., Ltd.
 * This program is free software; you can redistribute it and/or modify it under the terms of
 * the GNU General Public License as published by the Free Software Foundation; either version 3
 * of the License, or (at your option) any later version.
 */

#include "autoroute_tool.h"

#include <pcb_edit_frame.h>
#include <tools/pcb_actions.h>
#include <confirm.h>

#include <wx/filename.h>
#include <wx/stdpaths.h>
#include <wx/utils.h>


AUTOROUTE_TOOL::AUTOROUTE_TOOL() :
        PCB_TOOL_BASE( "pcbnew.Autorouter" )
{
}


static bool findRouter( wxString& aJava, wxString& aJar )
{
    wxGetEnv( wxS( "KEMICAD_JAVA" ), &aJava );
    wxGetEnv( wxS( "KEMICAD_FREEROUTING_JAR" ), &aJar );

    wxFileName exe( wxStandardPaths::Get().GetExecutablePath() );
    wxFileName base( exe.GetPath(), wxEmptyString );
    base.RemoveLastDir();
    base.AppendDir( wxS( "share" ) );
    base.AppendDir( wxS( "kemicad" ) );
    base.AppendDir( wxS( "autoroute" ) );

    if( aJar.IsEmpty() )
        aJar = wxFileName( base.GetPath(), wxS( "freerouting.jar" ) ).GetFullPath();

    if( aJava.IsEmpty() )
    {
        wxFileName java( base.GetPath(), wxS( "java.exe" ) );
        java.AppendDir( wxS( "jre" ) );
        java.AppendDir( wxS( "bin" ) );
        aJava = java.GetFullPath();
    }

    return wxFileExists( aJar ) && wxFileExists( aJava );
}


int AUTOROUTE_TOOL::autorouteBoard( const TOOL_EVENT& aEvent )
{
    PCB_EDIT_FRAME* frame = getEditFrame<PCB_EDIT_FRAME>();

    wxString java, jar;

    if( !findRouter( java, jar ) )
    {
        DisplayErrorMessage( frame, _( "Auto-router engine not found." ),
                             wxString::Format( wxS( "java: %s\njar: %s" ), java, jar ) );
        return 0;
    }

    wxString   tmp = wxFileName::CreateTempFileName( wxS( "kemicad_ar" ) );
    wxFileName dsn( tmp );
    dsn.SetExt( wxS( "dsn" ) );
    wxFileName ses( tmp );
    ses.SetExt( wxS( "ses" ) );
    wxRemoveFile( tmp );

    if( !frame->ExportSpecctraFile( dsn.GetFullPath() ) )
        return 0;

    wxArrayString argv;
    argv.Add( java );
    argv.Add( wxS( "-jar" ) );
    argv.Add( jar );
    argv.Add( wxS( "-de" ) );
    argv.Add( dsn.GetFullPath() );
    argv.Add( wxS( "-do" ) );
    argv.Add( ses.GetFullPath() );

    std::vector<const wchar_t*> cargv;

    for( const wxString& a : argv )
        cargv.push_back( a.wc_str() );

    cargv.push_back( nullptr );

    long rc;
    {
        wxBusyCursor busy;
        rc = wxExecute( const_cast<wchar_t**>( cargv.data() ), wxEXEC_SYNC | wxEXEC_HIDE_CONSOLE );
    }

    if( rc != 0 || !ses.FileExists() )
    {
        DisplayErrorMessage( frame, _( "Auto-router failed." ),
                             wxString::Format( wxS( "exit code %ld" ), rc ) );
    }
    else
    {
        frame->ImportSpecctraSession( ses.GetFullPath() );
    }

    wxRemoveFile( dsn.GetFullPath() );
    wxRemoveFile( ses.GetFullPath() );
    return 0;
}


void AUTOROUTE_TOOL::setTransitions()
{
    Go( &AUTOROUTE_TOOL::autorouteBoard, PCB_ACTIONS::autorouteBoard.MakeEvent() );
}
