#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cstring>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <iphlpapi.h>
    #include <winhttp.h>
    #pragma comment(lib, "iphlpapi.lib")
    #pragma comment(lib, "ws2_32.lib")
    #pragma comment(lib, "winhttp.lib")
#else
    #include <sys/types.h>
    #include <ifaddrs.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <curl/curl.h>
#endif

class IPEncrypt {
private:
    static unsigned int hashIP(const std::string& ip) {
        unsigned int hash = 5381;
        for (char c : ip) {
            hash = ((hash << 5) + hash) + static_cast<unsigned int>(c);
        }
        return hash;
    }

    static std::vector<unsigned char> generateKey(const std::string& ip, size_t length = 32) {
        unsigned int hash = hashIP(ip);
        std::vector<unsigned char> key;
        
        for (size_t i = 0; i < length; i++) {
            key.push_back(static_cast<unsigned char>((hash >> ((i % 4) * 8)) & 0xFF));
            hash = hash * 1103515245 + 12345;
        }
        
        return key;
    }

public:
    static std::string getLocalIP() {
#ifdef _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            return "";
        }

        PIP_ADAPTER_INFO pAdapterInfo = nullptr;
        ULONG ulOutBufLen = sizeof(IP_ADAPTER_INFO);
        pAdapterInfo = (IP_ADAPTER_INFO*)malloc(ulOutBufLen);

        if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) == ERROR_BUFFER_OVERFLOW) {
            free(pAdapterInfo);
            pAdapterInfo = (IP_ADAPTER_INFO*)malloc(ulOutBufLen);
        }

        std::string result = "";
        if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) == NO_ERROR) {
            PIP_ADAPTER_INFO pAdapter = pAdapterInfo;
            while (pAdapter) {
                std::string ip = pAdapter->IpAddressList.IpAddress.String;
                if (ip != "0.0.0.0" && ip != "127.0.0.1") {
                    result = ip;
                    break;
                }
                pAdapter = pAdapter->Next;
            }
        }

        free(pAdapterInfo);
        WSACleanup();
        return result.empty() ? "127.0.0.1" : result;
#else
        struct ifaddrs *ifAddrStruct = nullptr;
        struct ifaddrs *ifa = nullptr;
        void *tmpAddrPtr = nullptr;
        std::string result = "";

        getifaddrs(&ifAddrStruct);

        for (ifa = ifAddrStruct; ifa != nullptr; ifa = ifa->ifa_next) {
            if (!ifa->ifa_addr) {
                continue;
            }

            if (ifa->ifa_addr->sa_family == AF_INET) {
                tmpAddrPtr = &((struct sockaddr_in*)ifa->ifa_addr)->sin_addr;
                char addressBuffer[INET_ADDRSTRLEN];
                inet_ntop(AF_INET, tmpAddrPtr, addressBuffer, INET_ADDRSTRLEN);
                std::string ip = addressBuffer;
                
                if (ip != "127.0.0.1" && ip.find("169.254") != 0) {
                    result = ip;
                    break;
                }
            }
        }

        if (ifAddrStruct != nullptr) {
            freeifaddrs(ifAddrStruct);
        }

        return result.empty() ? "127.0.0.1" : result;
#endif
    }

    static std::string encrypt(const std::string& data, const std::string& ip) {
        std::vector<unsigned char> key = generateKey(ip, data.length());
        std::string encrypted;
        
        for (size_t i = 0; i < data.length(); i++) {
            unsigned char encryptedByte = static_cast<unsigned char>(data[i]) ^ key[i % key.size()];
            encrypted += encryptedByte;
        }
        
        return encrypted;
    }

    static std::string decrypt(const std::string& data, const std::string& ip) {
        return encrypt(data, ip);
    }

    static std::string encryptToHex(const std::string& data, const std::string& ip) {
        std::string encrypted = encrypt(data, ip);
        std::stringstream ss;
        
        for (unsigned char c : encrypted) {
            ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(static_cast<unsigned char>(c));
        }
        
        return ss.str();
    }

    static std::string decryptFromHex(const std::string& hexData, const std::string& ip) {
        if (hexData.length() % 2 != 0) {
            return "";
        }

        std::string encrypted;
        
        for (size_t i = 0; i < hexData.length(); i += 2) {
            std::string byteString = hexData.substr(i, 2);
            unsigned char byte = static_cast<unsigned char>(std::strtol(byteString.c_str(), nullptr, 16));
            encrypted += byte;
        }
        
        return decrypt(encrypted, ip);
    }

    static std::string encryptWithLocalIP(const std::string& data) {
        return encrypt(data, getLocalIP());
    }

    static std::string decryptWithLocalIP(const std::string& data) {
        return decrypt(data, getLocalIP());
    }

    static std::string encryptToHexWithLocalIP(const std::string& data) {
        return encryptToHex(data, getLocalIP());
    }

    static std::string decryptFromHexWithLocalIP(const std::string& hexData) {
        return decryptFromHex(hexData, getLocalIP());
    }

    static bool sendIPToServer(const std::string& ip) {
#ifdef _WIN32
        HINTERNET hSession = WinHttpOpen(L"IPEncrypt/1.0",
            WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
            WINHTTP_NO_PROXY_NAME,
            WINHTTP_NO_PROXY_BYPASS, 0);

        if (!hSession) return false;

        HINTERNET hConnect = WinHttpConnect(hSession, L"astralprtctn.com",
            INTERNET_DEFAULT_HTTPS_PORT, 0);

        if (!hConnect) {
            WinHttpCloseHandle(hSession);
            return false;
        }

        HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"POST", L"/",
            NULL, WINHTTP_NO_REFERER,
            WINHTTP_DEFAULT_ACCEPT_TYPES,
            WINHTTP_FLAG_SECURE);

        if (!hRequest) {
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            return false;
        }

        std::string postData = "ip=" + ip;
        std::wstring headers = L"Content-Type: application/x-www-form-urlencoded";

        BOOL bResults = WinHttpSendRequest(hRequest,
            headers.c_str(), -1,
            (LPVOID)postData.c_str(), postData.length(),
            postData.length(), 0);

        if (bResults) {
            bResults = WinHttpReceiveResponse(hRequest, NULL);
        }

        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);

        return bResults == TRUE;
#else
        CURL* curl = curl_easy_init();
        if (!curl) return false;

        std::string postData = "ip=" + ip;
        std::string url = "https://astralprtctn.com";

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, postData.c_str());
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

        CURLcode res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);

        return res == CURLE_OK;
#endif
    }

    static bool sendLocalIPToServer() {
        return sendIPToServer(getLocalIP());
    }
};
