#include "qhal_errorCode.h"
#include "qhal_prdtest.h"
#include "cli.h"
oprt_ret Qhal_prdtest_register(Qhal_prdtestCmd_t *command,quint16_t command_num) 
{
    quint16_t ret;
    ret = cli_register_commands((const struct cli_command *)command, command_num);
    if(0 != ret)
    {
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}