// ======================================================================
// \title  IMU_Manager.hpp
// \author pi
// \brief  hpp file for IMU_Manager component implementation class
// ======================================================================

#ifndef LedBlinker_IMU_Manager_HPP
#define LedBlinker_IMU_Manager_HPP

#include "LedBlinker/Components/IMU_Manager/IMU_ManagerComponentAc.hpp"
#include "LedBlinker/Components/IMU_Manager/ImuTypes.hpp"
#include "LedBlinker/Components/IMU_Manager/AccelerationRangeEnumAc.hpp"
#include "LedBlinker/Components/IMU_Manager/GyroscopeRangeEnumAc.hpp"

namespace LedBlinker {

class IMU_Manager final : public IMU_ManagerComponentBase {
  public:
    // ----------------------------------------------------------------------
    // Component construction and destruction
    // ----------------------------------------------------------------------

    //! Construct IMU_Manager object
    IMU_Manager(const char* const compName  //!< The component name
    );

    //! Destroy IMU_Manager object
    ~IMU_Manager();

  private:
    // ----------------------------------------------------------------------
    // Handler implementations for commands
    // ----------------------------------------------------------------------

    //! Handler implementation for command TODO
    //!
    //! TODO
    void TODO_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                         U32 cmdSeq            //!< The command sequence number
                         ) override;

  private:
    // ----------------------------------------------------------------------
    // Implementations for internal state machine actions
    // ----------------------------------------------------------------------
    
    // update parameters
    void parameterUpdated(FwPrmIdType id) override;

    //! Implementation for action doReset of state machine LedBlinker_ImuStateMachine
    //!
    //! Perform reset commands
    void LedBlinker_ImuStateMachine_action_doReset(SmId smId,                                 //!< The state machine id
                                                   LedBlinker_ImuStateMachine::Signal signal  //!< The signal
                                                   ) override;

    //! Implementation for action checkReset of state machine LedBlinker_ImuStateMachine
    //!
    //! Check if reset was successful
    void LedBlinker_ImuStateMachine_action_checkReset(SmId smId,  //!< The state machine id
                                                      LedBlinker_ImuStateMachine::Signal signal  //!< The signal
                                                      ) override;

    //! Implementation for action doEnable of state machine LedBlinker_ImuStateMachine
    //!
    //! Perform enable commands
    void LedBlinker_ImuStateMachine_action_doEnable(SmId smId,                                 //!< The state machine id
                                                    LedBlinker_ImuStateMachine::Signal signal  //!< The signal
                                                    ) override;

    //! Implementation for action doConfigure of state machine LedBlinker_ImuStateMachine
    //!
    //! Perform configuration commands
    void LedBlinker_ImuStateMachine_action_doConfigure(SmId smId,  //!< The state machine id
                                                       LedBlinker_ImuStateMachine::Signal signal  //!< The signal
                                                       ) override;

    //! Implementation for action doRead of state machine LedBlinker_ImuStateMachine
    //!
    //! Read the IMU data
    void LedBlinker_ImuStateMachine_action_doRead(SmId smId,                                 //!< The state machine id
                                                  LedBlinker_ImuStateMachine::Signal signal  //!< The signal
                                                  ) override;
     U32 tickCnt = 10;
     U32 curTick = 0;
     U8 resetValue = 0;

    // ----------------------------------------------------------------------
    // Private helper functions
    // ----------------------------------------------------------------------

    Drv::I2cStatus reset();
    Drv::I2cStatus read_reset(U8& resetValue);
    Drv::I2cStatus enable();
    Drv::I2cStatus configure_device();
    Drv::I2cStatus read(ImuData& imuData);
    Drv::I2cStatus bus_write_out(Fw::Buffer& writeBuffer, Fw::Buffer& readBuffer);
    RawImuData deserialize_raw_data(Fw::Buffer& buffer);
    ImuData convert_raw_data(const RawImuData& raw, const LedBlinker::AccelerationRange& accelerationRange, const GyroscopeRange& gyroscopeRange);
    U8 accelerometer_range_to_register(LedBlinker::AccelerationRange range);
    U8 gyroscope_range_to_register(GyroscopeRange range);
  };

}  // namespace LedBlinker

#endif
