module LedBlinker {
    @ Manages MPU-6050 6-DoF IMU through i2C bus
    active component IMU_Manager {

        # One async command/port is required for active components
        # This should be overridden by the developers with a useful command/port
        @ TODO
        async command TODO opcode 0

        @ Telemetry channel to report IMU Acceleration data
        telemetry Accel1: I16
        telemetry Accel2: I16
        telemetry Accel3: I16

        @ Telemetry channel to report IMU Gryoscope data
        telemetry Gyro1: I16
        telemetry Gyro2: I16
        telemetry Gyro3: I16

        @ Telemetry channel to report IMU Temperature data
        telemetry Temperature: I16

        @ Port sending calls to the i2c driver
        output port bus_write: Drv.I2c

        @ Use the IMUStateMachine
        state machine instance imuStateMachine: ImuStateMachine

        param ACCELLEROMETER_RANGE: AccelerationRange default AccelerationRange.RANGE_2G
        param GYROSCOPE_RANGE: GyroscopeRange default GyroscopeRange.RANGE_250DEG

        event ImuWaitReset(deviceAddr: U8) \
            severity activity low \
            format "Waiting for IMU reset at address {}"

        event ImuReset(deviceAddr: U8) \
            severity activity low \
            format "IMU reset successful at address {}"
        
        event ImuResetFailed(deviceAddr: U8, resetValue: U8) \
            severity warning high \
            format "IMU reset failed at address {} with reset value {}"

        event ResetNotSent(deviceAddr: U8) \
            severity warning high \
            format "Failed to send reset command to IMU at address {}"

        event AccelRangeSet(range: U8) \
            severity activity low \
            format "Accelerometer range set to {}"

        event GyroRangeSet(range: U8) \
            severity activity low \
            format "Gyroscope range set to {}"

        event I2cError(deviceAddr: U8, status: Drv.I2cStatus) \
            severity warning high \
            format "I2C error with device at address {}: status code {}"


        ##############################################################################
        #### Uncomment the following examples to start customizing your component ####
        ##############################################################################

        # @ Example async command
        # async command COMMAND_NAME(param_name: U32)

        # @ Example telemetry counter
        # telemetry ExampleCounter: U64

        # @ Example event
        # event ExampleStateEvent(example_state: Fw.On) severity activity high id 0 format "State set to {}"

        # @ Example port: receiving calls from the rate group
        # sync input port run: Svc.Sched

        # @ Example parameter
        # param PARAMETER_NAME: U32

        ###############################################################################
        # Standard AC Ports: Required for Channels, Events, Commands, and Parameters  #
        ###############################################################################
        @ Port for requesting the current time
        time get port timeCaller

        @ Port for sending command registrations
        command reg port cmdRegOut

        @ Port for receiving commands
        command recv port cmdIn

        @ Port for sending command responses
        command resp port cmdResponseOut

        @ Port for sending textual representation of events
        text event port logTextOut

        @ Port for sending events to downlink
        event port logOut

        @ Port for sending telemetry channels to downlink
        telemetry port tlmOut

        @ Port to return the value of a parameter
        param get port prmGetOut

        @Port to set the value of a parameter
        param set port prmSetOut

        
    }
}