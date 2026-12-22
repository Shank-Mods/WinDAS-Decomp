// Core headers as seen from MFC code.
//
// UI COMPAT: windows.h defines MessageBox as a macro (MessageBoxA here). The core interfaces
// IAppHost and ISgHost declare a virtual `MessageBox`; if the macro were active while their headers
// are parsed, this translation unit would see `MessageBoxA` while the core objects were compiled
// with `MessageBox` (same vtable slot, but an ODR violation). So the macro is suspended while the
// core headers are read. After this header, `MessageBox` means the Win32/MFC macro again; the only
// code that calls or overrides the core method (winhost.cpp) suspends it itself.
// No core file is changed for this.
#pragma once

#pragma push_macro("MessageBox")
#undef MessageBox

#include "app/app_files.h"
#include "app/app_globals.h"
#include "app/monitor_ops.h"
#include "app/windas_app.h"
#include "app/windas_doc.h"
#include "common/interfaces.h"
#include "common/settings.h"
#include "data/data_io.h"
#include "ecs/ecs_bus.h"
#include "ecs/ecs_port.h"
#include "ecs/serial_port.h"
#include "prc/MsgTable.h"
#include "prc/ProcedureRunner.h"
#include "sg/sg_ctrl.h"
#include "sg/sg_driver.h"
#include "sg/sg_pattern_generator.h"

#pragma pop_macro("MessageBox")
