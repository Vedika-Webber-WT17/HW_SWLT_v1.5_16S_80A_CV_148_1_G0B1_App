/*
 * bq769xx_data_memory_config_update.h
 *
 *  Created on: 07-May-2021
 *      Author: Admin
 */

#ifndef APPLICATION_HEADERS_UPDATES_BQ769XX_DATA_MEMORY_CONFIG_UPDATE_H_
#define APPLICATION_HEADERS_UPDATES_BQ769XX_DATA_MEMORY_CONFIG_UPDATE_H_

status_t read_BQ769xx_DataMemorySettings(void);

status_t write_BQ769xx_DataMemorySettings(uint8_t BMS_ConfigUpdateModeStatus);

status_t update_DMS_Calibration_Voltage(const Struct_Calibration_Voltage * caliVoltageRead);

status_t update_DMS_Calibration_Current(const Struct_Calibration_Current *caliCurrent);

status_t update_DMS_Calibration_VCellOffset(const Struct_Calibration_VCellOffset * caliVCellOffset);

status_t update_DMS_Calibration_CurrentOffset(const Struct_Calibration_Current_Offset * cali_CurrentOffset);

status_t update_DMS_Calibration_Temperature(const Struct_Calibration_Temperature *caliTemperature);

status_t update_DMS_Calibration_18K_TempModel(const Struct_Calibration_18K_TempModel *cali_18K_TempModel);

status_t update_DMS_Calibration_180K_TempModel(const Struct_Calibration_180K_TempModel *cali_180K_TempModel);

status_t update_DMS_Calibration_Custom_TempModel(const Struct_Calibration_Custom_TempModel *cali_Custom_TempModel);

status_t update_DMS_Calibration_CurrentDeadBand(const Struct_Calibration_CurrentDeadBand * caliCurrentDeadBand);

status_t update_DMS_Calibration_CUV(const Struct_Calibration_CUV * cali_CUV);

status_t update_DMS_Calibration_COV(const Struct_Calibration_COV * cali_COV);

status_t update_DMS_Settings_Configuration(const Struct_Settings_Configuration *configuration);

status_t update_DMS_Settings_Protection(const Struct_Settings_Protection *protection);

status_t update_DMS_Settings_Alarm(const Struct_Settings_Alarm *alarm);

status_t update_DMS_Settings_PermanentFailure(const Struct_Settings_PermanentFailure *permanentFailure);

status_t update_DMS_Settings_FET(const Struct_Settings_FET *FET);

status_t update_DMS_Settings_CurrentThreshold(const Struct_Settings_CurrentThreshold *currentThreshold);

status_t update_DMS_Settings_CellOpenWire(const Struct_Settings_CellOpenWire * cellOpenWire);

status_t update_DMS_Settings_Manufacturing(const Struct_Settings_Manufacturing *manufacturing);

status_t update_DMS_Settings_Balancing(const Struct_Settings_Balancing *balancing);

status_t update_DMS_Power_Shutdown(const Struct_Power_Shutdown *powerShutdown);

status_t update_DMS_Power_Sleep(const Struct_Power_Sleep *sleep);

status_t update_DMS_Protection_CUV(const Struct_Protection_CUV *prot_CUV);

status_t update_DMS_Protection_COV(const Struct_Protection_COV *prot_COV);

status_t update_DMS_Protection_COVL(const Struct_Protection_COVL *prot_COVL);

status_t update_DMS_Protection_OCC(const Struct_Protection_OCC *prot_OCC);

status_t update_DMS_Protection_OCD1(const Struct_Protection_OCD1 *prot_OCD1);

status_t update_DMS_Protection_OCD2(const Struct_Protection_OCD2 *prot_OCD2);

status_t update_DMS_Protection_SCD(const Struct_Protection_SCD *prot_SCD);

status_t update_DMS_Protection_OCD3(const Struct_Protection_OCD3 *prot_OCD3);

status_t update_DMS_Protection_OCD(const Struct_Protection_OCD *prot_OCD);

status_t update_DMS_Protection_OCDL(const Struct_Protection_OCDL *prot_OCDL);

status_t update_DMS_Protection_SCDL(const Struct_Protection_SCDL *prot_SCDL);

status_t update_DMS_Protection_OTC(const Struct_Protection_OTC *prot_OTC);

status_t update_DMS_Protection_OTD(const Struct_Protection_OTD *prot_OTD);

status_t update_DMS_Protection_OTF(const Struct_Protection_OTF *prot_OTF);

status_t update_DMS_Protection_OTINT(const Struct_Protection_OTINT *prot_OTINT);

status_t update_DMS_Protection_UTC(const Struct_Protection_UTC *prot_UTC);

status_t update_DMS_Protection_UTD(const Struct_Protection_UTD *prot_UTD);

status_t update_DMS_Protection_UTINT(const Struct_Protection_UTINT *prot_UTINT);

status_t update_DMS_Protection_Recovery(const Struct_Protection_Recovery *prot_Recovery);

status_t update_DMS_Protection_HWD(const Struct_Protection_HWD *prot_HWD);

status_t update_DMS_Protection_LoadDetect(const Struct_Protection_LoadDetect *prot_LoadDetect);

status_t update_DMS_Protection_PTO(const Struct_Protection_PTO *prot_PTO);

status_t update_DMS_PermanentFail_SUV(const Struct_Permanent_Fail_SUV *permanentFail_SUV);

status_t update_DMS_PermanentFail_SOV(const Struct_Permanent_Fail_SOV *permanentFail_SOV);

status_t update_DMS_PermanentFail_CFETF(const Struct_Permanent_Fail_CFETF *permanentFail_CFETF);

status_t update_DMS_PermanentFail_DFETF(const Struct_Permanent_Fail_DFETF *permanentFail_DFETF);

status_t read_DMS_Calibration_Voltage(Struct_Calibration_Voltage * caliVoltageRead);

status_t read_DMS_Calibration_Current(Struct_Calibration_Current *caliCurrent);

status_t read_DMS_Calibration_VCellOffset(Struct_Calibration_VCellOffset * caliVCellOffset);

status_t read_DMS_Calibration_CurrentOffset(Struct_Calibration_Current_Offset * cali_CurrentOffset);

status_t read_DMS_Calibration_Temperature( Struct_Calibration_Temperature *caliTemperature);

status_t read_DMS_Calibration_18K_TempModel( Struct_Calibration_18K_TempModel *cali_18K_TempModel);

status_t read_DMS_Calibration_180K_TempModel( Struct_Calibration_180K_TempModel *cali_180K_TempModel);

status_t read_DMS_Calibration_Custom_TempModel( Struct_Calibration_Custom_TempModel *cali_Custom_TempModel);

status_t read_DMS_Calibration_CurrentDeadBand(Struct_Calibration_CurrentDeadBand *caliCurrentDeadBand);

status_t read_DMS_Calibration_CUV(Struct_Calibration_CUV * cali_CUV);

status_t read_DMS_Calibration_COV(Struct_Calibration_COV * cali_COV);

status_t read_DMS_Settings_Configuration(Struct_Settings_Configuration *configuration);

status_t read_DMS_Settings_Protection(Struct_Settings_Protection *protection);

status_t read_DMS_Settings_Alarm(Struct_Settings_Alarm *alarm);

status_t read_DMS_Settings_PermanentFailure(Struct_Settings_PermanentFailure *permanentFailure);

status_t read_DMS_Settings_FET(Struct_Settings_FET *FET);

status_t read_DMS_Settings_CurrentThreshold(Struct_Settings_CurrentThreshold *currentThreshold);

status_t read_DMS_Settings_CellOpenWire(Struct_Settings_CellOpenWire *cellOpenWire);

status_t read_DMS_Settings_Manufacturing(Struct_Settings_Manufacturing *manufacturing);

status_t read_DMS_Settings_Balancing(Struct_Settings_Balancing *balancing);

status_t read_DMS_Power_Shutdown(Struct_Power_Shutdown *powerShutdown);

status_t read_DMS_Power_Sleep(Struct_Power_Sleep *sleep);

status_t read_DMS_Protection_CUV(Struct_Protection_CUV *prot_CUV);

status_t read_DMS_Protection_COV(Struct_Protection_COV *prot_COV);

status_t read_DMS_Protection_COVL(Struct_Protection_COVL *prot_COVL);

status_t read_DMS_Protection_OCC(Struct_Protection_OCC *prot_OCC);

status_t read_DMS_Protection_OCD1(Struct_Protection_OCD1 *prot_OCD1);

status_t read_DMS_Protection_OCD2(Struct_Protection_OCD2 *prot_OCD2);

status_t read_DMS_Protection_SCD(Struct_Protection_SCD *prot_SCD);

status_t read_DMS_Protection_OCD3(Struct_Protection_OCD3 *prot_OCD3);

status_t read_DMS_Protection_OCD(Struct_Protection_OCD *prot_OCD);

status_t read_DMS_Protection_OCDL(Struct_Protection_OCDL *prot_OCDL);

status_t read_DMS_Protection_SCDL(Struct_Protection_SCDL *prot_SCDL);

status_t read_DMS_Protection_OTC(Struct_Protection_OTC *prot_OTC);

status_t read_DMS_Protection_OTD(Struct_Protection_OTD *prot_OTD);

status_t read_DMS_Protection_OTF(Struct_Protection_OTF *prot_OTF);

status_t read_DMS_Protection_OTINT(Struct_Protection_OTINT *prot_OTINT);

status_t read_DMS_Protection_UTC(Struct_Protection_UTC *prot_UTC);

status_t read_DMS_Protection_UTD(Struct_Protection_UTD *prot_UTD);

status_t read_DMS_Protection_UTINT(Struct_Protection_UTINT *prot_UTINT);

status_t read_DMS_Protection_Recovery(Struct_Protection_Recovery *prot_Recovery);

status_t read_DMS_Protection_HWD(Struct_Protection_HWD *prot_HWD);

status_t read_DMS_Protection_LoadDetect(Struct_Protection_LoadDetect *prot_LoadDetect);

status_t read_DMS_PermanentFail_SUV(Struct_Permanent_Fail_SUV *permanentFail_SUV);

status_t read_DMS_PermanentFail_SOV(Struct_Permanent_Fail_SOV *permanentFail_SOV);

status_t read_DMS_PermanentFail_CFETF(Struct_Permanent_Fail_CFETF *permanentFail_CFETF);

status_t read_DMS_PermanentFail_DFETF(Struct_Permanent_Fail_DFETF *permanentFail_DFETF);

#endif /* APPLICATION_HEADERS_UPDATES_BQ769XX_DATA_MEMORY_CONFIG_UPDATE_H_ */
