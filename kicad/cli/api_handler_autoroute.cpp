/*
 * KemiCAD: api-server handler for RunAutoroute.
 * Copyright (C) 2026 Shenzhen Newlink Software Co., Ltd.
 * This program is free software; you can redistribute it and/or modify it under the terms of
 * the GNU General Public License as published by the Free Software Foundation; either version 3
 * of the License, or (at your option) any later version.
 */

#include "api_handler_autoroute.h"
#include "kemicad_router_exec.h"

#include <wx/filename.h>

using namespace kiapi::board::commands;


API_HANDLER_AUTOROUTE::API_HANDLER_AUTOROUTE()
{
    registerHandler<RunAutoroute, RunAutorouteResponse>( &API_HANDLER_AUTOROUTE::handleRunAutoroute );
}


static tl::unexpected<ApiResponseStatus> fail( const std::string& aMessage )
{
    ApiResponseStatus e;
    e.set_status( ApiStatusCode::AS_BAD_REQUEST );
    e.set_error_message( aMessage );
    return tl::unexpected( e );
}


HANDLER_RESULT<RunAutorouteResponse>
API_HANDLER_AUTOROUTE::handleRunAutoroute( const HANDLER_CONTEXT<RunAutoroute>& aCtx )
{
    const RunAutoroute& req = aCtx.Request;
    wxFileName          dsn( wxString::FromUTF8( req.dsn_path() ) );
    wxFileName          jar( wxString::FromUTF8( req.router_jar_path() ) );
    wxFileName          ses( wxString::FromUTF8( req.ses_path() ) );

    if( !dsn.IsAbsolute() || !dsn.FileExists() )
        return fail( "dsn_path must be an existing absolute path" );

    if( !ses.IsAbsolute() || req.ses_path().empty() )
        return fail( "ses_path must be an absolute path" );

    if( !jar.FileExists() || !jar.GetFullName().Lower().StartsWith( wxS( "freerouting" ) )
        || jar.GetExt().Lower() != wxS( "jar" ) )
    {
        return fail( "router_jar_path must be an existing freerouting*.jar" );
    }

    if( req.java_path().empty() || !wxFileName( wxString::FromUTF8( req.java_path() ) ).FileExists() )
        return fail( "java_path must be an existing Java executable" );

    std::vector<std::string> argv = { req.java_path(), "-jar", req.router_jar_path(),
                                      "-de", req.dsn_path(), "-do", req.ses_path() };

    for( const std::string& a : req.extra_args() )
        argv.push_back( a );

    if( ses.FileExists() )
        wxRemoveFile( ses.GetFullPath() );

    std::string err;
    int rc = KEMICAD_ROUTER::RunProcess( argv, req.timeout_seconds(), &err );

    if( rc == -1 )
        return fail( err );

    RunAutorouteResponse resp;
    resp.set_exit_code( rc );
    resp.set_ses_written( ses.FileExists() );
    return resp;
}
