#pragma once
#include <string>
#include <memory>
#include <grpcpp/grpcpp.h>
#include "authentication.grpc.pb.h"
#include "content.grpc.pb.h"
#include <fstream>

class AuthClient {
    std::unique_ptr<AuthenticationProto::AuthenticationService::Stub> authStub;
    std::string hostname {"localhost"};
    int portNo {50066};
    std::shared_ptr<grpc::Channel> grpcChannel;
public:
    AuthClient();
    UserProto::User GetUser(const std::string &user_uuid);
};

class ContentClient {
    std::unique_ptr<ContentProto::ContentService::Stub> contentStub;
    std::string hostname {"localhost"};
    int portNo {50055};
    std::shared_ptr<grpc::Channel> grpcChannel;

public:
    ContentClient();
    ContentProto::Site GetSite(const std::string &site_uuid);
};
