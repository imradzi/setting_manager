#pragma once
#ifdef _WIN32
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
#endif
#ifdef _WIN32
#include "winsock2.h"
#endif

#ifdef __clang__
#if __has_warning("-Wdeprecated-enum-enum-conversion")
#pragma clang diagnostic ignored "-Wdeprecated-enum-enum-conversion"  // warning: bitwise operation between different enumeration types ('XXXFlags_' and 'XXXFlagsPrivate_') is deprecated
#endif
#endif
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif
#include "wx/dataview.h"
#include "wx/grid.h"
#include "wx/clipbrd.h"
#include "boost/asio.hpp"
#include <fmt/format.h>
#include <fmt/xchar.h>
#include <boost/algorithm/string.hpp>
#include <boost/tokenizer.hpp>
#include <boost/json.hpp>
#include <nlohmann/json.hpp>

#include "logger.h"
#include "net.h"
#include "words.h"
#include "serverkeyrecord.h"
#include "wpTextCtrl.h"
#include "xmlParser.h"
#include "XRefTextCtrl.h"
#include "SessionPool.h"

#include "GenericKedaiRuncitApp.h"
#include "wpGrid.h"
#include "AccountGridTableBase.h"
#include "AccountGridCellAttrProvider.h"
#include "wpAccountGrid.h"
#include "AccountList.h"
#include "Sur.h"
#include "PharmacyClientApp.h"
#include "wpTextCtrl.h"
#include "TextButton.h"
#include "QRTextCtrl.h"
#include "gRPC_Client.h"

#include "ServerEventMapping.h"
#include "events.h"

#include "GenericKedaiRuncitFrame.h"
#include "BrowserBaseModel.h"
#include "GenericKedaiRuncitModel.h"
