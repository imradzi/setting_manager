#pragma once
#include <net.h>
#include <rDb.h>
#include <vector>
#include <boost/uuid/string_generator.hpp>
#include <boost/uuid/random_generator.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_io.hpp>

extern boost::uuids::random_generator_mt19937 uuidGen;

class SettingDB : public DB::SQLiteBase {
protected:
    static std::vector<DB::DBObjects> objectList;
    std::vector<DB::DBObjects> GetObjectList() const override {
        std::vector<DB::DBObjects> list = DB::SQLiteBase::GetObjectList();
        list.insert(list.end(), objectList.begin(), objectList.end());
        return list;
    }

public:
    SettingDB() : DB::SQLiteBase("setting.db") {}
    virtual ~SettingDB() { Close(); }
    void Initialize() override;
    void InitializeLocalVariables() override;
    void CheckStructure() override;
};
