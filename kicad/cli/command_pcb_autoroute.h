/*
 * KemiCAD: `kemicad-cli pcb autoroute` — external auto-router entry.
 * Copyright (C) 2026 Shenzhen Newlink Software Co., Ltd.
 * This program is free software; you can redistribute it and/or modify it under the terms of
 * the GNU General Public License as published by the Free Software Foundation; either version 3
 * of the License, or (at your option) any later version.
 */

#ifndef COMMAND_PCB_AUTOROUTE_H
#define COMMAND_PCB_AUTOROUTE_H

#include "command.h"

namespace CLI
{
class PCB_AUTOROUTE_COMMAND : public COMMAND
{
public:
    PCB_AUTOROUTE_COMMAND();

    /// Router argv given after a literal "--" (split off before argparse, which has no "--").
    static std::vector<std::string>& PassThrough();

protected:
    int doPerform( KIWAY& aKiway ) override;
};
}

#endif
