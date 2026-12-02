/*
 * KemiCAD: external auto-route tool.
 * Copyright (C) 2026 Shenzhen Newlink Software Co., Ltd.
 * This program is free software; you can redistribute it and/or modify it under the terms of
 * the GNU General Public License as published by the Free Software Foundation; either version 3
 * of the License, or (at your option) any later version.
 */

#pragma once

#include <tools/pcb_tool_base.h>


class AUTOROUTE_TOOL : public PCB_TOOL_BASE
{
public:
    AUTOROUTE_TOOL();
    ~AUTOROUTE_TOOL() {}

protected:
    void setTransitions() override;

private:
    int autorouteBoard( const TOOL_EVENT& aEvent );
};
