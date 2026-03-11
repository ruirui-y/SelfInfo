#include "UDPClient.h"
#include "Macro.h"

UDPClient::UDPClient(QObject *parent)
	: QObject(parent), m_timeout(HEART_BEAT_INTERVAL)
{
}

UDPClient::~UDPClient()
{}