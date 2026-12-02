/*
 * KemiCAD: api-server handler for RunAutoroute.
 * Copyright (C) 2026 Shenzhen Newlink Software Co., Ltd.
 * This program is free software; you can redistribute it and/or modify it under the terms of
 * the GNU General Public License as published by the Free Software Foundation; either version 3
 * of the License, or (at your option) any later version.
 */

#ifndef API_HANDLER_AUTOROUTE_H
#define API_HANDLER_AUTOROUTE_H

#include <api/api_handler.h>
#include <api/board/board_commands.pb.h>

class API_HANDLER_AUTOROUTE : public API_HANDLER
{
public:
    API_HANDLER_AUTOROUTE();

private:
    HANDLER_RESULT<kiapi::board::commands::RunAutorouteResponse>
    handleRunAutoroute( const HANDLER_CONTEXT<kiapi::board::commands::RunAutoroute>& aCtx );
};

#endif
