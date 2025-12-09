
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

#ifdef __WX__
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif
#include "wx/tokenzr.h"
#endif
#ifdef _USEPOSTGRESQL
#undef _USEPOSTGRESQL
#endif
#include "settingdb.h"

boost::uuids::random_generator_mt19937 uuidGen;

std::vector<DB::DBObjects> SettingDB::objectList {
    {"ul_keys", DB::Table,
        {"create table <TABLENAME>("
         "id integer primary key, "
         "key text, "
         "value text, "
         "description text, "
         "isDeleted integer, "
         "unique(key) "
         ")",
            "create index idx_<TABLENAME>_key on <TABLENAME>(key)", ""}},

    {"setting", DB::Table,
        {"create table <TABLENAME>("
         "deviceId text primary key, "
         "currentuser text, "  // uuid of the user
         "currentsite text, "  // uuid of the site
         "dateExpire integer "
         ")",
            "create index idx_<TABLENAME>_userid on <TABLENAME>(currentuser)", ""}}};

void SettingDB::Initialize() {
    DB::SQLiteBase::Initialize();
}

void SettingDB::InitializeLocalVariables() { DB::SQLiteBase::InitializeLocalVariables(); }

void SettingDB::CheckStructure() {
    DB::SQLiteBase::CheckStructure();
}
