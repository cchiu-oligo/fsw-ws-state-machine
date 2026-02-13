// ======================================================================
// \title  IMU_Manager.cpp
// \author pi
// \brief  cpp file for IMU_Manager component implementation class
// ======================================================================

#include "LedBlinker/Components/IMU_Manager/IMU_Manager.hpp"

namespace LedBlinker {

// ----------------------------------------------------------------------
// Component construction and destruction
// ----------------------------------------------------------------------

IMU_Manager ::IMU_Manager(const char* const compName) : IMU_ManagerComponentBase(compName) {}

IMU_Manager ::~IMU_Manager() {}

// ----------------------------------------------------------------------
// Handler implementations for commands
// ----------------------------------------------------------------------

void IMU_Manager ::TODO_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    // TODO
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

}  // namespace LedBlinker
