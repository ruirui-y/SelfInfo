// Fill out your copyright notice in the Description page of Project Settings.


#include "Tools/VRCommandTool.h"

#if PLATFORM_ANDROID
#include "Android/AndroidApplication.h"
#endif

#include "Dom/JsonObject.h"
#include "DemandDebug.h"

using namespace Debug;


VRCommandTool::VRCommandTool()
{
	GameNames.Add("MiNiWorld", "com.YourCompany.MiNiWorld");
	GameNames.Add("PVP", "com.YourCompany.PvP_VR");
}

VRCommandTool::~VRCommandTool()
{
}

bool VRCommandTool::LaunchAppByPackage(const FString& PackageName)
{
	// 获取游戏名称
	FString GameName = "";
	if (GameNames.Contains(PackageName))
	{
		GameName = GameNames[PackageName];
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Package name not found in GameNames!"));
		return false;
	}

#if PLATFORM_ANDROID
    // 获取JNI环境
    if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
    {
        jstring jPackageName = Env->NewStringUTF(TCHAR_TO_UTF8(*GameName));
        // 找到 GameActivity
		jobject Activity = FAndroidApplication::GetGameActivityThis();
		jclass ActivityClass = Env->GetObjectClass(Activity);
        if (ActivityClass)
        {
			// 获取LaunchAppByPackage函数
            jmethodID Method = Env->GetMethodID(ActivityClass, "LaunchAppByPackage", "(Ljava/lang/String;)V");
            if (Method)
            {
                Env->CallVoidMethod(Activity, Method, jPackageName);                                                // 调用
            }
        }

        Env->DeleteLocalRef(jPackageName);
    }
#else
    UE_LOG(LogTemp, Warning, TEXT("LaunchAppByPackage only works on Android!"));
#endif
	return true;
}

FString VRCommandTool::GetDeviceSerialNumber()
{
#if PLATFORM_ANDROID
	JNIEnv* Env = FAndroidApplication::GetJavaEnv();
	if (Env)
	{
		// 获取 ContentResolver
		jclass Class_Activity = Env->FindClass("android/app/Activity");
		jmethodID Method_getContentResolver = Env->GetMethodID(Class_Activity, "getContentResolver", "()Landroid/content/ContentResolver;");
		jobject ContentResolver = Env->CallObjectMethod(FAndroidApplication::GetGameActivityThis(), Method_getContentResolver);

		// 调用 Settings.Secure.getString(ContentResolver, "android_id")
		jclass Class_SettingsSecure = Env->FindClass("android/provider/Settings$Secure");
		jmethodID Method_getString = Env->GetStaticMethodID(Class_SettingsSecure, "getString", "(Landroid/content/ContentResolver;Ljava/lang/String;)Ljava/lang/String;");
		jstring ParamName = Env->NewStringUTF("android_id");
		jstring AndroidID = (jstring)Env->CallStaticObjectMethod(Class_SettingsSecure, Method_getString, ContentResolver, ParamName);

		// 转换为 FString
		const char* UTFString = Env->GetStringUTFChars(AndroidID, nullptr);
		FString Result(UTFString);
		Env->ReleaseStringUTFChars(AndroidID, UTFString);
		Env->DeleteLocalRef(ParamName);

		return Result;
	}
#endif
	return TEXT(""); // 非 Android 平台返回空
}

int32 VRCommandTool::GetDeviceBatteryPercent()
{
#if PLATFORM_ANDROID
	JNIEnv* Env = FAndroidApplication::GetJavaEnv();
	if (!Env) return -1;
	jclass Cls = FAndroidApplication::FindJavaClass("com/epicgames/unreal/GameActivity");
	jmethodID Mid = Env->GetMethodID(Cls, "GetDeviceBatteryLevel", "()I");
	jobject Activity = FAndroidApplication::GetGameActivityThis();
	if (Mid && Activity)
		return (int32)Env->CallIntMethod(Activity, Mid);
#endif
	return -1;
}

bool VRCommandTool::TryKillGameByPackage(const FString& PackageName)
{
	// 获取游戏名称
	FString GameName = "";
	if (GameNames.Contains(PackageName))
	{
		GameName = GameNames[PackageName];
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Package name not found in GameNames!"));
		return false;
	}

#if PLATFORM_ANDROID
	JNIEnv* Env = FAndroidApplication::GetJavaEnv();
	if (!Env)
	{
		UE_LOG(LogTemp, Warning, TEXT("TryKillGameByPackage: invalid JNIEnv"));
		return false;
	}

	// 找到 GameActivity 类（注意：FindJavaClass 返回局部引用）
	jclass GameActivityClass = FAndroidApplication::FindJavaClass("com/epicgames/unreal/GameActivity");
	if (GameActivityClass == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("TryKillGameByPackage: FindJavaClass failed"));
		return false;
	}

	// 方法签名：void TryKillBackgroundProcesses(String)
	jmethodID Mid = Env->GetMethodID(GameActivityClass, "TryKillBackgroundProcesses", "(Ljava/lang/String;)V");
	if (Mid == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("TryKillGameByPackage: GetMethodID(TryKillBackgroundProcesses) failed"));
		Env->DeleteLocalRef(GameActivityClass);
		return false;
	}

	// 获取当前 Activity 实例
	jobject Activity = FAndroidApplication::GetGameActivityThis();
	if (Activity == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("TryKillGameByPackage: GetGameActivityThis() returned null"));
		Env->DeleteLocalRef(GameActivityClass);
		return false;
	}

	// 转换参数并调用
	jstring JPkg = Env->NewStringUTF(TCHAR_TO_UTF8(*GameName));
	Env->CallVoidMethod(Activity, Mid, JPkg);

	// 检查 Java 异常
	if (Env->ExceptionCheck())
	{
		Env->ExceptionDescribe();
		Env->ExceptionClear();
		UE_LOG(LogTemp, Error, TEXT("TryKillGameByPackage: Java exception occurred calling TryKillBackgroundProcesses"));
		Env->DeleteLocalRef(JPkg);
		Env->DeleteLocalRef(GameActivityClass);
		return false;
	}

	// 清理本地引用
	Env->DeleteLocalRef(JPkg);
	Env->DeleteLocalRef(GameActivityClass);

	UE_LOG(LogTemp, Log, TEXT("TryKillGameByPackage: called TryKillBackgroundProcesses for %s"), *GameName);
	return true;
#else
	UE_LOG(LogTemp, Warning, TEXT("TryKillGameByPackage only works on Android"));
	return false;
#endif
}

void VRCommandTool::ReadConfig(FString QueryStr, FString& JsonResult, FString ConfigPath)
{
	if (FPaths::FileExists(ConfigPath))
	{
		FString ConfigContent;
		if (FFileHelper::LoadFileToString(ConfigContent, *ConfigPath))
		{
			TSharedPtr<FJsonObject> JsonObject;
			TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(ConfigContent);
			if (FJsonSerializer::Deserialize(JsonReader, JsonObject))
			{
				if (JsonObject->HasField(QueryStr))
				{
					JsonResult = JsonObject->GetStringField(QueryStr);
					UE_LOG(LogTemp, Log, TEXT("Query string found in config file! Result: %s"), *JsonResult);
					return;
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("Query string not found in config file!"));
				}
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("Failed to deserialize JSON!"));
			}
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to read config file!"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Config file not found!"));
	}
}

void VRCommandTool::WriteConfig(FString Key, FString Value, FString ConfigPath)
{
	// 定义最终要保存的 JSON 对象
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);

	// 如果文件存在，先读取再修改，避免覆盖其他配置
	if (FPaths::FileExists(ConfigPath))
	{
		FString ConfigContent;
		if (FFileHelper::LoadFileToString(ConfigContent, *ConfigPath))
		{
			TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(ConfigContent);
			FJsonSerializer::Deserialize(JsonReader, JsonObject);
		}
	}

	// 设置/更新字段
	JsonObject->SetStringField(Key, Value);

	// 转成字符串
	FString OutputString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
	if (FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer))
	{
		// 写入文件
		if (FFileHelper::SaveStringToFile(OutputString, *ConfigPath))
		{
			UE_LOG(LogTemp, Log, TEXT("Successfully wrote config! Key=%s, Value=%s"), *Key, *Value);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to write config file!"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to serialize JSON!"));
	}
}