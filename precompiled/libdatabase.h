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
#include <algorithm>
#include <functional>

#include <boost/algorithm/string.hpp>
#include <boost/tokenizer.hpp>
#include <boost/json.hpp>
#include <nlohmann/json.hpp>
#include <fmt/format.h>
#include <fmt/xchar.h>
#include "wx/numformatter.h"
#include "wx/tokenzr.h"
#include "wx/txtstrm.h"
#include "wx/wfstream.h"

#include <filesystem>
#include "eventbroadcaster.h" 
#include "serverkeyrecord.h"
#include "ExcelReader.h"
#include "PDFWriter.h"
#include "GenericKedaiRuncitDB.h"
#include "GlobalDB.h"
#include "GetStock.h"
#include "ServerManager.h"
#include "globalfunction.h"
#include "SessionPool.h"
#include "CrossTabUtil.h"

#include <grpc/grpc.h>
#include <grpcpp/security/server_credentials.h>
#include <grpcpp/server.h>
#include <grpcpp/server_builder.h>
#include <grpcpp/server_context.h>

#include "auth_database.pb.h"
#include "auth_database.grpc.pb.h"
