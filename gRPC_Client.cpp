#include "gRPC_Client.h"
#include "settingdb.h"

#include <fmt/format.h>
#include <memory>

#include <fstream>

constexpr auto URL = "{host}:{port}";
constexpr unsigned int defaultAuthenticationPortNo {50066};
constexpr unsigned int defaultContentPortNo {50055};  // content_manager port no

AuthClient::AuthClient() {
    try {
        auto db = std::make_unique<SettingDB>();
        db->Open(true);
        auto reg = db->GetRegistry();
        hostname = reg->GetKey("authentication_server", hostname);
        portNo = reg->GetKey<int>("authentication_portno", defaultAuthenticationPortNo);

        std::string hostIP {GetHostIP(hostname)};
        std::string url = fmt::format(URL, fmt::arg("host", hostIP), fmt::arg("port", portNo));
        grpcChannel = grpc::CreateChannel(url, grpc::InsecureChannelCredentials());
        authStub = AuthenticationProto::AuthenticationService::NewStub(grpcChannel);
    } catch (std::exception &e) {
        std::cout << fmt::format("AuthClient constructor: grpc exception: {}", e.what()) << std::endl;
    } catch (...) {
        std::cout << "AuthClient constructor: unknown exception.." << std::endl;
    }
}

UserProto::User AuthClient::GetUser(const std::string &user_uuid) {
    auto name = "SettingManager::GetUser";
    try {
        grpc::ClientContext context;
        UserProto::User user;
        user.set_user_uuid(user_uuid);
        auto status = authStub->GetUser(&context, user, &user);
        user.clear_password();
        if (status.ok()) {
            return user;
        }
    } catch (std::exception &e) {
        std::cout << name << " std::exception: " << e.what() << std::endl;
    } catch (...) {
    }
    return UserProto::User();
}

ContentClient::ContentClient() {
    try {
        auto db = std::make_unique<SettingDB>();
        db->Open(true);
        auto reg = db->GetRegistry();
        hostname = reg->GetKey("content_server", hostname);
        portNo = reg->GetKey<int>("content_portno", defaultContentPortNo);

        std::string hostIP {GetHostIP(hostname)};
        std::string url = fmt::format(URL, fmt::arg("host", hostIP), fmt::arg("port", portNo));
        grpcChannel = grpc::CreateChannel(url, grpc::InsecureChannelCredentials());
        contentStub = ContentProto::ContentService::NewStub(grpcChannel);
    } catch (std::exception &e) {
        std::cout << fmt::format("ContentClient constructor: grpc exception: {}", e.what()) << std::endl;
    } catch (...) {
        std::cout << "ContentClient constructor: unknown exception.." << std::endl;
    }
}

ContentProto::Site ContentClient::GetSite(const std::string &site_uuid) {
    auto name = "SettingManager::GetSite";
    try {
        grpc::ClientContext context;
        ContentProto::Site res;
        ContentProto::IdRecord id;
        id.set_uuid(site_uuid);
        auto status = contentStub->GetSite(&context, id, &res);
        if (status.ok()) {
            return res;
        }
    } catch (std::exception &e) {
        std::cout << name << " std::exception: " << e.what() << std::endl;
    } catch (...) {
    }
    return ContentProto::Site();
}
