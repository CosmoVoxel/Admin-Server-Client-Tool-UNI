#pragma once
#include <Actions/ActionSystem.h>
#include <SystemManager/OperatingSystemManager.h>
#include <Actions/ActionStructures.h>

// ------------------------------ Actions Implementations ------------------------------ //
class RunCommand final : public BaseAction<CmdResult_S, CmdCommand_S>
{
public:
    RunCommand() : BaseAction("RunCommand", true)
    {
    }

protected:
    CmdResult_S perform() override
    {
        CmdResult_S cmd_command;
        cmd_command.result = OperatingSystemManager::ExecuteCommand(input_data.command);
        return cmd_command;
    }
};

class GetClientStatus final : public BaseAction<PCStatus_S_OUT>
{
public:
    GetClientStatus() : BaseAction("GetClientStatus", false)
    {
    }

protected:
    PCStatus_S_OUT perform() override
    {
        PCStatus_S_OUT pc_status;
        pc_status.ip = OperatingSystemManager::GetClientIP();
        pc_status.mac = OperatingSystemManager::GetClientMAC();
        pc_status.os = OperatingSystemManager::GetClientOS();
        return pc_status;
    }
};

class IsClientUp final : public BaseAction<IsClientUp_S>
{
public:
    IsClientUp() : BaseAction("IsClientUp", false){}
protected:
    IsClientUp_S perform() override
    {
        return IsClientUp_S{true};
    };
};

class CaptureScreen final : public BaseAction<ScreenshotResult_S>
{
public:
    CaptureScreen() : BaseAction("CaptureScreen", false)
    {
    }

protected:
    ScreenshotResult_S perform() override
    {
        ScreenshotResult_S result;
        result.image_data = OperatingSystemManager::CaptureScreen();
        return result;
    }
};

class GetHardwareInfo final : public BaseAction<HardwareInfo_S>
{
public:
    GetHardwareInfo() : BaseAction("GetHardwareInfo", false)
    {
    }

protected:
    HardwareInfo_S perform() override
    {
        HardwareInfo_S hardware_info;
        hardware_info.cpu_serial = OperatingSystemManager::GetClientCPUSerial();
        hardware_info.motherboard_serial = OperatingSystemManager::GetClientMotherboardSerial();
        hardware_info.hdd_serial = OperatingSystemManager::GetClientHDDSerial();
        return hardware_info;
    }
};

// ------------------------------ Actions Registration ------------------------------ //

//!TODO: Register all actions here
class ActionRegistry
{
public:
    using Actions = std::vector<std::shared_ptr<Action>>;

    Actions on_startup_actions = {
        std::make_shared<GetClientStatus>(),
        std::make_shared<GetHardwareInfo>()
    };
    Actions client_actions = {
        std::make_shared<RunCommand>(),
        std::make_shared<GetClientStatus>(),
        std::make_shared<CaptureScreen>(),
        std::make_shared<GetHardwareInfo>()
    };

    // Actions that will execute for status update.
    Actions status_update_actions = {
        std::make_shared<IsClientUp>()
    };
};

inline ActionRegistry action_registry;