module LedBlinker {
    @ Define ImuStateMachine State Machine
    state machine ImuStateMachine {
        @ Initial state: reset the device
        initial enter BOOT

        @ Reset the IMU
        state BOOT {
            on success enter READ_RESET
            on tick do { doReset }
        }

        @ Read the reset value to ensure the device is responding
        state READ_RESET {
            on success enter ENABLE
            on error enter BOOT
            on tick do { checkReset }
        }

        @ Enable Imu data flows
        state ENABLE {
            on success enter CONFIGURE
            on error enter BOOT
            on tick do { doEnable }
        }

        @ Configure the IMU
        state CONFIGURE {
            on success enter READ
            on error enter BOOT
            on tick do { doConfigure }
        }

        @ Read data from the IMU
        state READ {
            on error enter BOOT
            on tick do { doRead }
        }

        @ Rate-group driven tick signal
        signal tick

        @ Current state passed successfully
        signal success 

        @ Current state errored
        signal error

        @ Perform reset commands
        action doReset
        
        @ Check if reset was successful
        action checkReset

        @Perform enable commands
        action doEnable

        @ Perform configuration commands
        action doConfigure

        @ Read the IMU data
        action doRead
    }
}