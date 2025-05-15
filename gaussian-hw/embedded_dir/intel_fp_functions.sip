set_global_assignment -entity "intel_fp_functions" -library "lib_intel_fp_functions" -name IP_TOOL_NAME "altera_fp_functions"
set_global_assignment -entity "intel_fp_functions" -library "lib_intel_fp_functions" -name IP_TOOL_VERSION "21.1"
set_global_assignment -entity "intel_fp_functions" -library "lib_intel_fp_functions" -name IP_TOOL_ENV "mwpim"
set_global_assignment -library "lib_intel_fp_functions" -name SPD_FILE [file join $::quartus(sip_path) "intel_fp_functions.spd"]

set_global_assignment -library "lib_intel_fp_functions" -name MISC_FILE [file join $::quartus(sip_path) "intel_fp_functions_sim/intel_fp_functions.vo"]
