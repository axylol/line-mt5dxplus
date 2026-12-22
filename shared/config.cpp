#include "config.h"
#include <toml.hpp>
#include "input.h"

void Config::load()
{
    {
        toml::table config;
        try
        {
            config = toml::parse_file("config.toml");
        }
        catch (const toml::parse_error &err)
        {
            printf("Error parsing config.toml: %s\n", err.what());
        }

        this->terminal = config["terminal"].is_boolean() ? config["terminal"].as_boolean()->get() : false;
        this->camera = config["camera"].is_boolean() ? config["camera"].as_boolean()->get() : true;
        this->terminalProxy = config["terminal_proxy"].is_boolean() ? config["terminal_proxy"].as_boolean()->get() : false;
        this->serialDigits = config["serial_digits"].is_integer() ? config["serial_digits"].as_integer()->get() : 491192;
        this->fpsLimiter = config["fps_limiter"].is_boolean() ? config["fps_limiter"].as_boolean()->get() : true;

        if (config["bana"].is_table())
        {
            auto banaConfig = config["bana"];
            
            this->bana = banaConfig["enabled"].is_boolean() ? banaConfig["enabled"].as_boolean()->get() : true;
            snprintf(this->accessCode, sizeof(this->accessCode), "%s", banaConfig["access_code"].is_string() ? banaConfig["access_code"].as_string()->get().c_str() : "30730273167899430416");
            snprintf(this->chipId, sizeof(this->chipId), "%s", banaConfig["chip_id"].is_string() ? banaConfig["chip_id"].as_string()->get().c_str() : "00000000000000000000000000000000");
        }
        else
        {
            this->bana = true;
            snprintf(this->accessCode, sizeof(this->accessCode), "30730273167899430416");
            snprintf(this->chipId, sizeof(this->chipId), "00000000000000000000000000000000");
        }

        if (config["input"].is_table())
        {
            auto inputConfig = config["input"];
            this->input = inputConfig["enabled"].is_boolean() ? inputConfig["enabled"].as_boolean()->get() : true;
            this->inputBackground = inputConfig["background"].is_boolean() ? inputConfig["background"].as_boolean()->get() : false;
            this->inputPsHidApi = inputConfig["sdl_ps_hid_api"].is_boolean() ? inputConfig["sdl_ps_hid_api"].as_boolean()->get() : true;
            this->inputRawInput = inputConfig["sdl_raw_input"].is_boolean() ? inputConfig["sdl_raw_input"].as_boolean()->get() : true;
        } else {
            this->input = true;
            this->inputBackground = false;
            this->inputPsHidApi = true;
            this->inputRawInput = true;
        }

        if (config["touch"].is_table())
        {
            auto touchConfig = config["touch"];
            this->touch = touchConfig["enabled"].is_boolean() ? touchConfig["enabled"].as_boolean()->get() : true;
        } else {
            this->touch = true;
        }

        if (config["real_bana"].is_table())
        {
            auto realBanaConfig = config["real_bana"];
            this->realBana = realBanaConfig["enabled"].is_boolean() ? realBanaConfig["enabled"].as_boolean()->get() : false;
        } else {
            this->realBana = false;
        }

        if (config["network"].is_table())
        {
            auto networkConfig = config["network"];
            snprintf(this->networkMuchaHost, sizeof(this->networkMuchaHost), "%s", networkConfig["mucha_host"].is_string() ? networkConfig["mucha_host"].as_string()->get().c_str() : "mucha5dxplus.local");
            this->networkMuchaPort = networkConfig["mucha_port"].is_integer() ? networkConfig["mucha_port"].as_integer()->get() : 0;
            snprintf(this->networkBindInterfaceIp, sizeof(this->networkBindInterfaceIp), "%s", networkConfig["bind_interface_ip"].is_string() ? networkConfig["bind_interface_ip"].as_string()->get().c_str() : "0.0.0.0");
        } else {
            snprintf(this->networkMuchaHost, sizeof(this->networkMuchaHost), "mucha5dxplus.local");
            this->networkMuchaPort = 0;
            snprintf(this->networkBindInterfaceIp, sizeof(this->networkBindInterfaceIp), "0.0.0.0");
        }

        if (config["res_patch"].is_table())
        {
            auto resPatchConfig = config["res_patch"];

            if (resPatchConfig["enabled"].is_boolean())
            {
                this->resPatch = resPatchConfig["enabled"].as_boolean()->get();
                this->resPatchWidth = resPatchConfig["width"].as_integer()->get();
                this->resPatchHeight = resPatchConfig["height"].as_integer()->get();
            }
            else
            {
                this->resPatch = false;
            }
        } else {
            this->resPatch = false;
        }
    }

    {
        toml::table config;
        try
        {
            config = toml::parse_file("input.toml");
        }
        catch (const toml::parse_error &err)
        {
            printf("Error parsing input.toml: %s\n", err.what());
        }

        input_config_read(config);
    }
}

void Config::save()
{
    {
        toml::table config;

        config.insert_or_assign("terminal", this->terminal);
        config.insert_or_assign("camera", this->camera);
        config.insert_or_assign("terminal_proxy", this->terminalProxy);
        config.insert_or_assign("serial_digits", this->serialDigits);
        config.insert_or_assign("fps_limiter", this->fpsLimiter);

        toml::table banaConfig;
        banaConfig.insert_or_assign("enabled", this->bana);
        banaConfig.insert_or_assign("access_code", this->accessCode);
        banaConfig.insert_or_assign("chip_id", this->chipId);
        config.insert_or_assign("bana", banaConfig);

        toml::table inputConfig;
        inputConfig.insert_or_assign("enabled", this->input);
        inputConfig.insert_or_assign("background", this->inputBackground);
        inputConfig.insert_or_assign("sdl_ps_hid_api", this->inputPsHidApi);
        inputConfig.insert_or_assign("sdl_raw_input", this->inputRawInput);
        config.insert_or_assign("input", inputConfig);

        toml::table touchConfig;
        touchConfig.insert_or_assign("enabled", this->touch);
        config.insert_or_assign("input", touchConfig);
        
        toml::table realBanaConfig;
        realBanaConfig.insert_or_assign("enabled", this->realBana);
        config.insert_or_assign("real_bana", realBanaConfig);
        
        toml::table networkConfig;
        networkConfig.insert_or_assign("mucha_host", this->networkMuchaHost);
        networkConfig.insert_or_assign("mucha_port", this->networkMuchaPort);
        networkConfig.insert_or_assign("bind_interface_ip", this->networkBindInterfaceIp);
        config.insert_or_assign("network", networkConfig);

        toml::table resPatchConfig;
        resPatchConfig.insert_or_assign("enabled", this->resPatch);
        resPatchConfig.insert_or_assign("width", this->resPatchWidth);
        resPatchConfig.insert_or_assign("height", this->resPatchHeight);
        config.insert_or_assign("res_patch", resPatchConfig);

        std::ofstream file;
        file.open("config.toml");
        if (file.is_open())
        {
            file << config;
            file.close();
        }
        else
        {
            printf("Error writing config.toml\n");
        }
    }
    {
        toml::table config = input_config_write();

        std::ofstream file;
        file.open("input.toml");
        if (file.is_open())
        {
            file << config;
            file.close();
        }
        else
        {
            printf("Error writing input.toml\n");
        }
    }
}

Config config;