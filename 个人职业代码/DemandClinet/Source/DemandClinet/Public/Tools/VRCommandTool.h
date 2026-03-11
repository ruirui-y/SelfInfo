// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "singletion.h"

/**
 * 
 */
class DEMANDCLINET_API VRCommandTool : public Singleton<VRCommandTool>
{
	friend class Singleton<VRCommandTool>;
public:
	VRCommandTool();
	~VRCommandTool();

public:
	bool LaunchAppByPackage(const FString& PackageName);																	// 启动程序
	void ReadConfig(FString QueryStr, FString& JsonResult, FString ConfigPath = "/sdcard/Documents/config/config.json");
	void WriteConfig(FString Key, FString Value, FString ConfigPath = "/sdcard/Documents/config/config.json");
	FString GetDeviceSerialNumber();
	int32 GetDeviceBatteryPercent();																						// 获取电量
	bool TryKillGameByPackage(const FString& PackageName);																	// 尝试杀死游戏包

public:
	FString MiniWorldGameName;
	TMap<FString, FString> GameNames;
};