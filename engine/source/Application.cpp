#include "Application.h"

namespace eng
{
	void Application::SetNeedsToBeClosed(bool value)
	{
		m_needsToBeClosed = value;
	}
	bool Application::NeedToBeClosed()
	{
		return m_needsToBeClosed;
	}
}