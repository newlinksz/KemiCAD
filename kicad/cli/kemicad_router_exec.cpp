/*
 * KemiCAD: external auto-router process runner.
 * Copyright (C) 2026 Shenzhen Newlink Software Co., Ltd.
 * This program is free software; you can redistribute it and/or modify it under the terms of
 * the GNU General Public License as published by the Free Software Foundation; either version 3
 * of the License, or (at your option) any later version.
 */

#include "kemicad_router_exec.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

static std::wstring widen( const std::string& s )
{
    if( s.empty() )
        return std::wstring();

    int n = MultiByteToWideChar( CP_UTF8, 0, s.data(), (int) s.size(), nullptr, 0 );
    std::wstring w( n, L'\0' );
    MultiByteToWideChar( CP_UTF8, 0, s.data(), (int) s.size(), w.data(), n );
    return w;
}

// Quote one argument for CommandLineToArgvW / MSVCRT parsing.
static void appendQuoted( std::wstring& aCmd, const std::wstring& aArg )
{
    if( !aCmd.empty() )
        aCmd += L' ';

    if( !aArg.empty() && aArg.find_first_of( L" \t\n\v\"" ) == std::wstring::npos )
    {
        aCmd += aArg;
        return;
    }

    aCmd += L'"';

    for( size_t i = 0;; ++i )
    {
        size_t bs = 0;

        while( i < aArg.size() && aArg[i] == L'\\' )
        {
            ++i;
            ++bs;
        }

        if( i == aArg.size() )
        {
            aCmd.append( bs * 2, L'\\' );
            break;
        }
        else if( aArg[i] == L'"' )
        {
            aCmd.append( bs * 2 + 1, L'\\' );
            aCmd += L'"';
        }
        else
        {
            aCmd.append( bs, L'\\' );
            aCmd += aArg[i];
        }
    }

    aCmd += L'"';
}


int KEMICAD_ROUTER::RunProcess( const std::vector<std::string>& aArgv, unsigned aTimeoutSeconds,
                                std::string* aError )
{
    if( aArgv.empty() )
    {
        if( aError )
            *aError = "empty command";

        return -1;
    }

    std::wstring cmd;

    for( const std::string& a : aArgv )
        appendQuoted( cmd, widen( a ) );

    HANDLE job = CreateJobObjectW( nullptr, nullptr );

    if( job )
    {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION li{};
        li.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        SetInformationJobObject( job, JobObjectExtendedLimitInformation, &li, sizeof( li ) );
    }

    STARTUPINFOW        si{};
    PROCESS_INFORMATION pi{};
    si.cb = sizeof( si );
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = GetStdHandle( STD_INPUT_HANDLE );
    si.hStdOutput = GetStdHandle( STD_OUTPUT_HANDLE );
    si.hStdError = GetStdHandle( STD_ERROR_HANDLE );


    if( !CreateProcessW( nullptr, cmd.data(), nullptr, nullptr, TRUE, CREATE_SUSPENDED,
                         nullptr, nullptr, &si, &pi ) )
    {
        if( aError )
            *aError = "cannot start " + aArgv[0] + " (error " + std::to_string( GetLastError() ) + ")";

        if( job )
            CloseHandle( job );

        return -1;
    }

    if( job )
        AssignProcessToJobObject( job, pi.hProcess );

    ResumeThread( pi.hThread );
    CloseHandle( pi.hThread );

    DWORD w = WaitForSingleObject( pi.hProcess, aTimeoutSeconds ? aTimeoutSeconds * 1000 : INFINITE );
    int   rc;

    if( w == WAIT_TIMEOUT )
    {
        TerminateProcess( pi.hProcess, 1 );
        WaitForSingleObject( pi.hProcess, 5000 );
        rc = -2;

        if( aError )
            *aError = "timeout";
    }
    else
    {
        DWORD code = 1;
        GetExitCodeProcess( pi.hProcess, &code );
        rc = (int) code;
    }

    CloseHandle( pi.hProcess );

    if( job )
        CloseHandle( job ); // kills any remaining children

    return rc;
}

#else
#include <sys/wait.h>
#include <unistd.h>

int KEMICAD_ROUTER::RunProcess( const std::vector<std::string>& aArgv, unsigned, std::string* aError )
{
    if( aArgv.empty() )
        return -1;

    pid_t pid = fork();

    if( pid == 0 )
    {
        std::vector<char*> av;

        for( const std::string& a : aArgv )
            av.push_back( const_cast<char*>( a.c_str() ) );

        av.push_back( nullptr );
        execvp( av[0], av.data() );
        _exit( 127 );
    }

    int st = 0;

    if( pid < 0 || waitpid( pid, &st, 0 ) < 0 )
    {
        if( aError )
            *aError = "cannot start " + aArgv[0];

        return -1;
    }

    return WIFEXITED( st ) ? WEXITSTATUS( st ) : 1;
}
#endif
