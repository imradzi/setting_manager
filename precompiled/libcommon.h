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
#include "wx/file.h"
#include "wx/sstream.h"
#include "wx/wfstream.h"

#include <boost/algorithm/string.hpp>
#include <boost/tokenizer.hpp>
#include <boost/json.hpp>
#include <nlohmann/json.hpp>
#include <algorithm>
#include <boost/algorithm/string.hpp>
#include <chrono>
#include <filesystem>
#include <float.h>
#include <fmt/format.h>
#include <fmt/xchar.h>
#include <format>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string_view>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "guid.h"
#include "expression.h"

#include "global.h"
#include "net.h"
#include "words.h"
#include "serverkeyrecord.h"
#include "logger.h"
#include "sqlexception.h"
#include "timefunctions.h"

#ifndef NO_XLS
#include "ExcelReader.h"
#endif
#include "PDFWriter.h"
#include "PPOSQR.h"
