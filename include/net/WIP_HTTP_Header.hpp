/******************************************************************************
 *@@sourcefile WIP_HTTP_Header.hpp:
 *      Header file for WIP_HTTP_Header.cpp.
 *
 *@@include #include "net\WIP_HTTP_Header.hpp"
 */

#ifndef WIP_HTTP_HEADER_INCLUDED
#define WIP_HTTP_HEADER_INCLUDED

#include <os2.h>
#include "base/bs_string.h"

/******************************************************************************
 *@@ WIP_HTTP_Header:
 *      <P>Class to store HTTP response headers.
 */

class WIP_HTTP_Header
{
    friend class WIP_HTTP_Response;
  private:
    string _strHeaderName;
    string _strHeaderValue;
  public:
    WIP_HTTP_Header(PCSZ pcszLine);
    WIP_HTTP_Header(const WIP_HTTP_Header& wipHTTP_Header);

    VOID AppendValue(PCSZ pcszLine);
};

#endif // not WIP_HTTP_HEADER_INCLUDED
