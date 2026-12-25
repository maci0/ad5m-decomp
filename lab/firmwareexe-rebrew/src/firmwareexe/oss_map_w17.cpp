// OSS SDK std::shared_ptr<std::iostream> / std::move helpers (-O0 -fno-exceptions -fPIC)
// Matches firmwareExe 0x002dcc94, 0x002dcd20, 0x002dcd34

#include <iostream>
#include <memory>
#include <sstream>

static std::shared_ptr<std::iostream> _oss_map_w17_trigger()
{
    std::shared_ptr<std::iostream> content;
    content = std::make_shared<std::stringstream>();
    return content;
}

// Explicit instantiations to ensure symbols are emitted
template std::shared_ptr<std::iostream> &
std::shared_ptr<std::iostream>::operator=<std::stringstream>(std::shared_ptr<std::stringstream> &&);

// ADDRESS: FIRMWAREEXE 0x002dcc94
// SYMBOL: _ZNSt10shared_ptrISdEaSISt18basic_stringstreamIcSt11char_traitsIcESaIcEEEERS0_OS_IT_E
static void _anchor_2dcc94() {}

// ADDRESS: FIRMWAREEXE 0x002dcd20
// SYMBOL: _ZSt4moveIRSt12__shared_ptrISt18basic_stringstreamIcSt11char_traitsIcESaIcEELN9__gnu_cxx12_Lock_policyE2EEEONSt16remove_referenceIT_E4typeEOSB_
static void _anchor_2dcd20() {}

// ADDRESS: FIRMWAREEXE 0x002dcd34
// SYMBOL: _ZNSt12__shared_ptrISdLN9__gnu_cxx12_Lock_policyE2EEaSISt18basic_stringstreamIcSt11char_traitsIcESaIcEEEERS2_OS_IT_LS1_2EE
static void _anchor_2dcd34() {}
