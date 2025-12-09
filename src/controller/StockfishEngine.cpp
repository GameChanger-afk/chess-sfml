#include "StockfishEngine.hpp"
#include <windows.h>
#include <chrono>
#include <stdexcept>
#include <string>
#include <thread>

namespace chess
{

struct StockfishEngine::Impl
{
    HANDLE hChildStdOutRd = nullptr;
    HANDLE hChildStdInWr = nullptr;
    PROCESS_INFORMATION pi = {};
    bool initialized = false;
};

StockfishEngine::StockfishEngine(const std::string& enginePath)
    : m_impl(std::make_unique<Impl>())
{
    SECURITY_ATTRIBUTES sa = {};
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;

    HANDLE hChildStdOutWd, hChildStdInRd;

    if (!CreatePipe(&hChildStdInRd, &m_impl->hChildStdInWr, &sa, 0))
        throw std::runtime_error("cannot create stdin pipe");

    if (!CreatePipe(&m_impl->hChildStdOutRd, &hChildStdOutWd, &sa, 0))
        throw std::runtime_error("cannot create stdout pipe");

    if (!SetHandleInformation(m_impl->hChildStdInWr, HANDLE_FLAG_INHERIT, 0))
        throw std::runtime_error("cannot set stdin handle");
    if (!SetHandleInformation(m_impl->hChildStdOutRd, HANDLE_FLAG_INHERIT, 0))
        throw std::runtime_error("cannot set stdout handle");

    STARTUPINFOA si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    si.hStdInput = hChildStdInRd;
    si.hStdOutput = hChildStdOutWd;
    si.hStdError = hChildStdOutWd;

    std::string cmd = enginePath;
    if (!CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, TRUE, CREATE_NEW_CONSOLE, nullptr, nullptr, &si, &m_impl->pi))
    {
        throw std::runtime_error("cannot start engine: " + enginePath);
    }

    CloseHandle(hChildStdInRd);
    CloseHandle(hChildStdOutWd);
}

StockfishEngine::~StockfishEngine()
{
    if (m_impl->hChildStdInWr)
    {
        DWORD written;
        const char* quitCmd = "quit\n";
        WriteFile(m_impl->hChildStdInWr, quitCmd, 5, &written, nullptr);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        TerminateProcess(m_impl->pi.hProcess, 0);
        CloseHandle(m_impl->pi.hProcess);
        CloseHandle(m_impl->pi.hThread);
        CloseHandle(m_impl->hChildStdInWr);
        CloseHandle(m_impl->hChildStdOutRd);
    }
}

void StockfishEngine::initialize()
{
    if (m_impl->initialized) return;

    DWORD written;
    const char* uciCmd = "uci\n";
    WriteFile(m_impl->hChildStdInWr, uciCmd, 4, &written, nullptr);

    char buffer[1024];
    std::string response;
    while (true)
    {
        DWORD readBytes;
        if (ReadFile(m_impl->hChildStdOutRd, buffer, sizeof(buffer) - 1, &readBytes, nullptr) && readBytes > 0)
        {
            buffer[readBytes] = '\0';
            response += buffer;
            if (response.find("uciok") != std::string::npos) break;
        }
    }
    m_impl->initialized = true;
}

std::string StockfishEngine::getBestMove(const std::vector<std::string>& history, int depth)
{
    std::string cmd = "position startpos";
    if (!history.empty())
    {
        cmd += " moves";
        for (const auto& m : history) cmd += " " + m;
    }
    cmd += "\n";

    DWORD written;
    WriteFile(m_impl->hChildStdInWr, cmd.c_str(), static_cast<DWORD>(cmd.size()), &written, nullptr);

    std::string goCmd = "go depth " + std::to_string(depth) + "\n";
    WriteFile(m_impl->hChildStdInWr, goCmd.c_str(), static_cast<DWORD>(goCmd.size()), &written, nullptr);

    char buffer[1024];
    std::string response;
    while (true)
    {
        DWORD readBytes;
        if (ReadFile(m_impl->hChildStdOutRd, buffer, sizeof(buffer) - 1, &readBytes, nullptr) && readBytes > 0)
        {
            buffer[readBytes] = '\0';
            response += buffer;
            auto pos = response.find("bestmove ");
            if (pos != std::string::npos)
            {
                pos += 9;
                size_t end = response.find_first_of(" \r\n", pos);
                return response.substr(pos, end - pos);
            }
        }
    }
}

} // namespace chess

