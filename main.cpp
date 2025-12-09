#include <chrono>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <chrono>

#include <fmt/format.h>
#include <signal.h>
#include <grpc/grpc.h>
#include <grpcpp/security/server_credentials.h>
#include <grpcpp/server.h>
#include <grpcpp/server_builder.h>
#include <grpcpp/server_context.h>
#include <boost/uuid/string_generator.hpp>
#include <boost/uuid/random_generator.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_io.hpp>

#include "setting.pb.h"
#include "setting.grpc.pb.h"
#include "user.pb.h"
#include "user.grpc.pb.h"

#include <boost/uuid/uuid.hpp>
#include <mailio/mailboxes.hpp>
#include <mailio/message.hpp>
#include "settingdb.h"
#include "gRPC_Client.h"
#include "sqlexception.h"

using namespace std::chrono_literals;

constexpr unsigned int portNumber {50077};

std::unique_ptr<grpc::Server> doc_service_thread;

long GetRandom(long lo, long hi) {
    long r = hi - lo + 1;
    return (rand() % r) + lo;
}

std::string GetRandomNumberString(int nMax) {
    std::string res;
    const long ofs = '9' - '0';
    for (int i = 0; i < nMax; i++) {
        int cof = GetRandom(0L, ofs);
        char c = '0' + cof;
        res.push_back(c);
    }
    return res;
}

namespace {
    class SettingService final : public ::SettingProto::SettingService::Service {
        // std::string GetMetaValue(::grpc::ServerContext* context, const std::string& key) {
        //     auto metaMap = context->client_metadata();
        //     auto it = metaMap.find(key);
        //     if (it == metaMap.end()) throw StringException("not authenticated.");
        //     return it->second.data();
        // }

        // std::string GetSessionId(::grpc::ServerContext* context) { return GetMetaValue(context, "ppos-authentication"); }
        std::unique_ptr<AuthClient> authClient;
        std::unique_ptr<ContentClient> contentClient;

    public:
        explicit SettingService() {
            // authClient = std::make_unique<AuthClient>();
            // contentClient = std::make_unique<ContentClient>();
        }

        ::grpc::Status GetDate(::grpc::ServerContext* context, const google::protobuf::Empty* request, UserProto::Date* timestamp) override {
            std::cout << "SettingManager::GetDate called." << std::endl;
            auto time_now = std::chrono::system_clock().now();
            auto epoch_sec = std::chrono::duration_cast<std::chrono::seconds>(time_now.time_since_epoch()).count();
            auto epoch_nano = std::chrono::duration_cast<std::chrono::nanoseconds>(time_now.time_since_epoch()).count();

            timestamp->mutable_datetime()->set_seconds(epoch_sec);
            timestamp->mutable_datetime()->set_nanos(epoch_nano - epoch_sec * 1000000000);
            std::cout << "SettingManager::Returning " << FormatDate(time_now) << " -> " << epoch_sec << " sec " << epoch_nano << " ns" << std::endl;
            std::cout.flush();
            return ::grpc::Status::OK;
        }

        ::grpc::Status GetSetting(::grpc::ServerContext* context, const SettingProto::DeviceId* request, SettingProto::Setting* response) override {
            try {
                std::cout << fmt::format("SettingManager::GetSetting called. device=[{}]", request->id()) << std::endl;
                auto db = std::make_unique<SettingDB>();
                db->Open();
                auto stt = db->GetSession().PrepareStatement("select currentuser, currentsite from setting where deviceId=@deviceid");
                stt->Bind("@deviceid", request->id());
                auto rs = stt->ExecuteQuery();
                response->set_user_uuid(rs->Get(0));
                response->set_selected_site_uuid(rs->Get(1));
                response->set_device_id(request->id());
                return grpc::Status::OK;
            } catch (wpSQLException& e) {
                std::cout << "\nContentManager:: sql exception: " << e.message << std::endl;
            } catch (std::exception& e) {
                std::cout << "\nContentManager:: std exception: " << e.what() << std::endl;
            }
            return ::grpc::Status::CANCELLED;
        }

        ::grpc::Status WriteSetting(::grpc::ServerContext* context, const SettingProto::Setting* request, google::protobuf::Empty* response) override {
            try {
                std::cout << fmt::format("SettingManager::WriteSetting called. device=[{}]", request->device_id()) << std::endl;
                auto db = std::make_unique<SettingDB>();
                db->Open();
                auto stt = db->GetSession().PrepareStatement("replace into setting(deviceId, currentuser, currentsite, dateExpire) values(@deviceid, @useruuid, @siteuuid, @dateexpire)");
                stt->Bind("@deviceid", request->device_id());
                stt->Bind("@useruuid", request->user_uuid());
                stt->Bind("@siteuuid", request->selected_site_uuid());
                stt->Bind("@dateexpire", TimePoint::clock::now() + std::chrono::hours(36));
                stt->ExecuteUpdate();
                return grpc::Status::OK;
            } catch (wpSQLException& e) {
                std::cout << "\nContentManager:: sql exception: " << e.message << std::endl;
            } catch (std::exception& e) {
                std::cout << "\nContentManager:: std exception: " << e.what() << std::endl;
            }
            return ::grpc::Status::CANCELLED;
        }
    };
}

std::atomic<bool> isShuttingDown {false};

void StartService() {
    std::thread _local([] {
        try {
            std::string url = fmt::format("0.0.0.0:{}", portNumber);
            std::string server_address(url);

            std::cout << "Initializing service..." << std::endl;
            SettingService service;

            std::cout << "Initializing builder..." << std::endl;
            grpc::ServerBuilder builder;

            std::cout << "Add listener..." << std::endl;
            builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());

            std::cout << "Register service..." << std::endl;
            builder.RegisterService(&service);

            std::cout << "creating thread..." << std::endl;
            doc_service_thread = builder.BuildAndStart();
            if (doc_service_thread) {
                std::cout << fmt::format("Setting Service started on {url}", fmt::arg("url", url)) << std::endl;
                std::cout.flush();
                doc_service_thread->Wait();
            } else
                std::cout << fmt::format("Setting Service fail to start on {url}", fmt::arg("url", url)) << std::endl;
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
        }
    });
    _local.detach();

    std::thread _local2([] {
        try {
            while (!isShuttingDown) {
                auto db = std::make_unique<SettingDB>();
                db->Open();
                auto stt = db->GetSession().PrepareStatement("delete from setting where dateExpire >= @dateexpire");
                stt->Bind("@dateexpire", TimePoint::clock::now());
                stt->ExecuteUpdate();
                if (isShuttingDown) break;
                std::this_thread::sleep_for(5min);
            }
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
        }
    });
    _local2.detach();
}

void StopService() {
    std::cout << "Stopping Setting Service... " << std::endl;
    if (doc_service_thread) {
        std::cout << "Waiting for Setting Service thread" << std::endl;
        std::cout.flush();
        doc_service_thread->Shutdown();
    }
    std::cout << "Setting Service - stopped." << std::endl;
    std::cout.flush();
}

#ifdef _WIN32
BOOL WINAPI ConsoleHandler(DWORD event) {
    bool rc = false;  // return false is telling we are not handling anything; so it should continue;
    switch (event) {
        case CTRL_C_EVENT:
            std::cout << "CTRL-C pressed" << std::endl;
            rc = isShuttingDown = true;
            break;
        case CTRL_BREAK_EVENT:
            std::cout << "CTRL-BREAK pressed" << std::endl;
            rc = isShuttingDown = true;
            break;
        case CTRL_CLOSE_EVENT:
            std::cout << "Window is closing" << std::endl;
            rc = isShuttingDown = true;
            break;
        case CTRL_LOGOFF_EVENT:
            std::cout << "User is logging off" << std::endl;
            rc = isShuttingDown = true;
            break;
        case CTRL_SHUTDOWN_EVENT:
            std::cout << "System is shutting down" << std::endl;
            rc = isShuttingDown = true;
            break;
    }
    return rc;
}
#else
void ConsoleHandler(int signal) {
    switch (signal) {
        case SIGABRT:
            std::cout << "\nSIGABRT received" << std::endl;
            isShuttingDown = true;
            break;
        case SIGTERM:
            std::cout << "\nSIGTERM received" << std::endl;
            isShuttingDown = true;
            break;
        case SIGINT:
            std::cout << "\nSIGINT received" << std::endl;
            isShuttingDown = true;
            break;
        default:
            std::cout << "\nSIGNAL " + std::to_string(signal) << std::endl;
    }
    std::cout << "ConsoleHandler() - calling ShuttingDown()." << std::endl;
    std::cout.flush();
}
#endif

int main() {
    srand(time(NULL));
#ifdef _WIN32
    if (SetConsoleCtrlHandler((PHANDLER_ROUTINE)ConsoleHandler, TRUE) == FALSE) {
        ShowLog("Cannot set control-c handler");
    }
#else
    signal(SIGABRT, ConsoleHandler);
    signal(SIGTERM, ConsoleHandler);
    signal(SIGINT, ConsoleHandler);
#endif
    try {
        auto settingDB = std::make_unique<SettingDB>();
        settingDB->Open(true);
        settingDB->CheckSchemaAndRestructure();
    } catch (wpSQLException& e) {
        std::cout << "Error starting the db: " << e.message << std::endl;
        return 1;
    } catch (std::exception& e) {
        std::cout << "Error starting the db: " << e.what() << std::endl;
        return 1;
    }

    StartService();
    while (!isShuttingDown) {
        std::this_thread::sleep_for(200ms);
    }
    StopService();
    return 0;
}
