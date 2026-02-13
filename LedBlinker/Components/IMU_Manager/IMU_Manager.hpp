// ======================================================================
// \title  IMU_Manager.hpp
// \author pi
// \brief  hpp file for IMU_Manager component implementation class
// ======================================================================

#ifndef LedBlinker_IMU_Manager_HPP
#define LedBlinker_IMU_Manager_HPP

#include "LedBlinker/Components/IMU_Manager/IMU_ManagerComponentAc.hpp"
#include "LedBlinker/Components/IMU_Manager/ImuTypes.hpp"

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

    Drv::I2cStatus reset();
    Drv::I2cStatus read_reset(U8& value);
    Drv::I2cStatus enable();
    Drv::I2cStatus configure_device();
    Drv::I2cStatus read(ImuData& imuData);
    RawImuData deserialize_raw_data(Fw::Buffer& buffer);
    ImuData convert_raw_data(const RawImuData& raw, const AccelerationRange& accelerationRange, const GyroscopeRange& gyroscopeRange);
    U8 accelerometer_range_to_register(AccelerationRange range);
    U8 gyroscope_range_to_register(GyroscopeRange range);
    Drv::I2cStatus bus_write(Fw::Buffer& writeBuffer, Fw::Buffer& readBuffer);
  };

}  // namespace LedBlinker

#endif
