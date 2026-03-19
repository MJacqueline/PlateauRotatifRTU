#include "carte_ni.h"
#include <windows.h>
#include <qDebug.h>

CarteNI::CarteNI(){
    this->msgErreur[0]= '\0';
    this->device[0]= '\0';
}

CarteNI::~CarteNI() {
    if(taskHandleDI != 0) {
        DAQmxClearTask(taskHandleDI);
    }
    if(taskHandleDO != 0) {
        DAQmxClearTask(taskHandleDO);
    }
    if(taskHandleAI != 0) {
        DAQmxClearTask(taskHandleAI);
    }
    if(taskHandleAO != 0) {
        DAQmxClearTask(taskHandleAO);
    }
}

int CarteNI::initTacheDI(){
    this->taskHandleDI = 0;
    if((error = DAQmxCreateTask("", &taskHandleDI)) != 0) return error;
    if((error = DAQmxCreateDIChan(taskHandleDI, device, "", DAQmx_Val_ChanForAllLines)) != 0) return error;
    if((error = DAQmxStartTask(taskHandleDI)) != 0) return error;
    return error;
}

int CarteNI::initTacheDO(){
    this->taskHandleDO = 0;
    if((error = DAQmxCreateTask("", &taskHandleDO)) != 0) return error;
    if((error = DAQmxCreateDOChan(taskHandleDO, device, "", DAQmx_Val_ChanForAllLines)) != 0) return error;
    if((error = DAQmxStartTask(taskHandleDO)) != 0) return error;
    return error;
}

int CarteNI::clearTacheDI(void){
    if(taskHandleDI != 0) {
        error=DAQmxStopTask(taskHandleDI);
        error=DAQmxClearTask(taskHandleDI);
    }
    else
        error=0;
    return error;
}

int CarteNI::clearTacheDO(void){
    if(taskHandleDO != 0) {
        error=DAQmxStopTask(taskHandleDO);
        error=DAQmxClearTask(taskHandleDO);
    }
    else
        error=0;
    return error;
}

int CarteNI::lireDI(unsigned char* dataLu, int nbVal) {
    error = DAQmxReadDigitalLines(taskHandleDI, 1, 10.0, DAQmx_Val_GroupByChannel, (uInt8*)dataLu, (uInt32) nbVal, NULL, NULL, NULL);
    return (error);
}

int CarteNI::ecrireDO(unsigned char* dataEcrit) {
    int error = 0;
    error = DAQmxWriteDigitalLines(taskHandleDO, 1, 1, 10.0, DAQmx_Val_GroupByChannel, dataEcrit, NULL, NULL);
    return (error);
}

void CarteNI::setDevice(char *dev){
    strcpy_s(device, dev );
}

char* CarteNI::getMsgErreur(int erreur){
    if( DAQmxFailed(erreur) )
        DAQmxGetExtendedErrorInfo(msgErreur, 2048);
    return msgErreur;
}

