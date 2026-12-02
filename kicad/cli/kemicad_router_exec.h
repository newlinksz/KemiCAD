/*
 * KemiCAD: external auto-router process runner.
 * Copyright (C) 2026 Shenzhen Newlink Software Co., Ltd.
 * This program is free software; you can redistribute it and/or modify it under the terms of
 * the GNU General Public License as published by the Free Software Foundation; either version 3
 * of the License, or (at your option) any later version.
 */

#ifndef KEMICAD_ROUTER_EXEC_H
#define KEMICAD_ROUTER_EXEC_H

#include <string>
#include <vector>

namespace KEMICAD_ROUTER
{
/**
 * Run aArgv (UTF-8, argv[0] = executable) inheriting stdio, inside a kill-on-close job so the
 * router dies with this process.  aTimeoutSeconds = 0 means no timeout.
 * @return the child's exit code, or -1 if it could not be started, -2 on timeout.
 */
int RunProcess( const std::vector<std::string>& aArgv, unsigned aTimeoutSeconds,
                std::string* aError = nullptr );
}

#endif
