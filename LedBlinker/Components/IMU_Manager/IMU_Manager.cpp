// ======================================================================
// \title  IMU_Manager.cpp
// \author pi
// \brief  cpp file for IMU_Manager component implementation class
// ======================================================================

#include "LedBlinker/Components/IMU_Manager/IMU_Manager.hpp"
#include "LedBlinker/Components/IMU_Manager/ImuTypes.hpp"

namespace LedBlinker {

// ----------------------------------------------------------------------
// Component construction and destruction
// ----------------------------------------------------------------------

IMU_Manager ::IMU_Manager(const char* const compName) : IMU_ManagerComponentBase(compName) {}

IMU_Manager ::~IMU_Manager() {}

// ----------------------------------------------------------------------
// Handler implementations for commands
// ----------------------------------------------------------------------

void IMU_Manager ::parameterUpdated(FwPrmIdType id) {
    Fw::ParamValid isValid = Fw::ParamValid::INVALID;
    switch (id) {
        case PARAMID_ACCELLEROMETER_RANGE: {
            // Read back the parameter value
            const U32 interval = this->paramGet_ACCELLEROMETER_RANGE(isValid);
            // NOTE: isValid is always VALID in parameterUpdated as it was just properly set
            FW_ASSERT(isValid == Fw::ParamValid::VALID, static_cast<FwAssertArgType>(isValid));

            // Emit the accelerometer range set event
            this->log_ACTIVITY_LO_AccelRangeSet(interval);
            break;
        }
        case PARAMID_GYROSCOPE_RANGE: {
            // Read back the parameter value
            const U32 interval = this->paramGet_GYROSCOPE_RANGE(isValid);
            // NOTE: isValid is always VALID in parameterUpdated as it was just properly set
            FW_ASSERT(isValid == Fw::ParamValid::VALID, static_cast<FwAssertArgType>(isValid));

            // Emit the gyroscope range set event
            this->log_ACTIVITY_LO_GyroRangeSet(interval);
            break;
        }
        default:
            FW_ASSERT(0, static_cast<FwAssertArgType>(id));
            break;
    }    
}

void IMU_Manager ::TODO_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    // TODO
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

// ----------------------------------------------------------------------
// Implementations for internal state machine actions
// ----------------------------------------------------------------------

void IMU_Manager ::LedBlinker_ImuStateMachine_action_doReset(SmId smId, LedBlinker_ImuStateMachine::Signal signal) {
    FW_ASSERT(smId == SmId::imuStateMachine);
    Drv::I2cStatus status = this->reset();
    if (status != Drv::I2cStatus::I2C_OK) {
        // log I2c error
        this->log_WARNING_HI_I2cError(DEVICE_DEFAULT_ADDRESS, status);
        this->imuStateMachine_sendSignal_error();
    }
    else {
        // log successful reset
        this->log_ACTIVITY_LO_ImuReset(DEVICE_DEFAULT_ADDRESS); 
        this->imuStateMachine_sendSignal_success();
    }
}

void IMU_Manager ::LedBlinker_ImuStateMachine_action_checkReset(SmId smId, LedBlinker_ImuStateMachine::Signal signal) {
    // TODO
    FW_ASSERT(smId == SmId::imuStateMachine);

    if (curTick < tickCnt) {
        curTick++;
        this->log_ACTIVITY_LO_ImuWaitReset(DEVICE_DEFAULT_ADDRESS); 
    } else {
        Drv::I2cStatus status = this->read_reset(this->resetValue);
        if (status != Drv::I2cStatus::I2C_OK) {
            // log I2c error
            this->log_WARNING_HI_I2cError(DEVICE_DEFAULT_ADDRESS, status);
            this->imuStateMachine_sendSignal_error();
        }
        else {
            // log waiting for reset
            this->log_ACTIVITY_LO_ImuWaitReset(DEVICE_DEFAULT_ADDRESS);
            if( (this->resetValue >>7) != 0 ) {
                // log reset failure
                this->log_WARNING_HI_ImuResetFailed(DEVICE_DEFAULT_ADDRESS, this->resetValue);
                this->imuStateMachine_sendSignal_error();
                return;
            }

            // log successful reset
            this->log_ACTIVITY_LO_ImuReset(DEVICE_DEFAULT_ADDRESS); 
            
            this->imuStateMachine_sendSignal_success();
        }
    }
}

void IMU_Manager ::LedBlinker_ImuStateMachine_action_doEnable(SmId smId, LedBlinker_ImuStateMachine::Signal signal) {
    // TODO
    FW_ASSERT(smId == SmId::imuStateMachine);

    Drv::I2cStatus status = this->enable();
    if (status != Drv::I2cStatus::I2C_OK) {
        // log I2c error
        this->log_WARNING_HI_I2cError(DEVICE_DEFAULT_ADDRESS, status);
        this->imuStateMachine_sendSignal_error();
    }
    else {
        // log successful reset
        this->log_ACTIVITY_LO_ImuWaitReset(DEVICE_DEFAULT_ADDRESS); 
        this->imuStateMachine_sendSignal_success();
    }
}

void IMU_Manager ::LedBlinker_ImuStateMachine_action_doConfigure(SmId smId, LedBlinker_ImuStateMachine::Signal signal) {
    // TODO
    FW_ASSERT(smId == SmId::imuStateMachine);

    Drv::I2cStatus status = this->configure_device();
    if (status != Drv::I2cStatus::I2C_OK) {
        // log I2c error
        this->log_WARNING_HI_I2cError(DEVICE_DEFAULT_ADDRESS, status);
        this->imuStateMachine_sendSignal_error();
    }
    else {
        // log successful reset
        this->log_ACTIVITY_LO_ImuWaitReset(DEVICE_DEFAULT_ADDRESS); 
        this->imuStateMachine_sendSignal_success();
    }
}

void IMU_Manager ::LedBlinker_ImuStateMachine_action_doRead(SmId smId, LedBlinker_ImuStateMachine::Signal signal) {
    // TODO
}

Drv::I2cStatus IMU_Manager ::bus_write_out(Fw::Buffer& writeBuffer, Fw::Buffer& readBuffer) {
    Drv::I2cStatus status;
    FW_ASSERT(writeBuffer.isValid());
    if (readBuffer.isValid()) {
        status = this->busWriteRead_out(0, this->m_address, writeBuffer, readBuffer);
    } else {
        status = this->busWrite_out(0, this->m_address, writeBuffer);
    }
    return status;

}

}  // namespace LedBlinker
