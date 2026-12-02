/*
 * KemiCAD: `kemicad-cli pcb autoroute` — external auto-router entry.
 *
 *   kemicad-cli pcb autoroute --check
 *       exit 0 when the autoroute entry is available.
 *   kemicad-cli pcb autoroute --exec [--timeout N] -- <router argv...>
 *       engine mode used by KiCadAutoDesign: run the router process
 *       (e.g. java -jar freerouting.jar -de x.dsn -do x.ses) and return its exit code.
 *
 * Copyright (C) 2026 Shenzhen Newlink Software Co., Ltd.
 * This program is free software; you can redistribute it and/or modify it under the terms of
 * the GNU General Public License as published by the Free Software Foundation; either version 3
 * of the License, or (at your option) any later version.
 */

#include "command_pcb_autoroute.h"
#include "kemicad_router_exec.h"

#include <cli/exit_codes.h>
#include <string_utils.h>

#include <algorithm>
#include <cstdio>

#define ARG_CHECK "--check"
#define ARG_EXEC "--exec"
#define ARG_TIMEOUT "--timeout"
std::vector<std::string>& CLI::PCB_AUTOROUTE_COMMAND::PassThrough()
{
    static std::vector<std::string> s;
    return s;
}

#define ARG_ROUTER "router_argv"


CLI::PCB_AUTOROUTE_COMMAND::PCB_AUTOROUTE_COMMAND() : COMMAND( "autoroute" )
{
    m_argParser.add_description( UTF8STDSTR( _( "Auto-router entry (feature: autoroute)" ) ) );

    m_argParser.add_argument( ARG_CHECK )
            .help( UTF8STDSTR( _( "check that the autoroute entry is available" ) ) )
            .flag();

    m_argParser.add_argument( ARG_EXEC )
            .help( UTF8STDSTR( _( "run the router command given after -- (engine mode)" ) ) )
            .flag();

    m_argParser.add_argument( ARG_TIMEOUT )
            .help( UTF8STDSTR( _( "router timeout in seconds (0 = none)" ) ) )
            .scan<'i', int>()
            .default_value( 0 );

    m_argParser.add_argument( ARG_ROUTER ).remaining().help( UTF8STDSTR( _( "router argv" ) ) );
}


int CLI::PCB_AUTOROUTE_COMMAND::doPerform( KIWAY& aKiway )
{
    if( m_argParser.get<bool>( ARG_CHECK ) )
    {
        fprintf( stdout, "autoroute: ok\n" );
        return EXIT_CODES::OK;
    }

    if( !m_argParser.get<bool>( ARG_EXEC ) )
    {
        fprintf( stderr, "pcb autoroute: use --check or --exec -- <router argv> "
                         "(board-level routing is driven by KiCadAutoDesign)\n" );
        return EXIT_CODES::ERR_ARGS;
    }

    std::vector<std::string> argv;

    try
    {
        argv = m_argParser.get<std::vector<std::string>>( ARG_ROUTER );
    }
    catch( ... )
    {
    }

    if( !PassThrough().empty() )
        argv = PassThrough();

    if( !argv.empty() && argv.front() == "--" )
        argv.erase( argv.begin() );

    if( argv.empty() )
    {
        fprintf( stderr, "pcb autoroute --exec: missing router command after --\n" );
        return EXIT_CODES::ERR_ARGS;
    }

    fflush( stdout );
    std::string err;
    int rc = KEMICAD_ROUTER::RunProcess( argv, (unsigned) std::max( 0, m_argParser.get<int>( ARG_TIMEOUT ) ),
                                         &err );

    if( rc < 0 )
    {
        fprintf( stderr, "pcb autoroute: %s\n", err.c_str() );
        return EXIT_CODES::ERR_UNKNOWN;
    }

    return rc;
}
