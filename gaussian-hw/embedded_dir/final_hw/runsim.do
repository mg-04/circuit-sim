#set QSYS_SIMDIR_MULT ./fp_mult_sim
#set QSYS_SIMDIR_DIV ./fp_div_sim
#set QSYS_SIMDIR_SUB ./fp_sub_sim

#source $QSYS_SIMDIR_MULT/mentor/msim_setup.tcl
#source $QSYS_SIMDIR_DIV/mentor/msim_setup.tcl
#source $QSYS_SIMDIR_SUB/mentor/msim_setup.tcl

set QSYS_SIMDIR ./fp_mult_sim
source $QSYS_SIMDIR/mentor/msim_setup.tcl

set QSYS_SIMDIR ./fp_div_sim
source $QSYS_SIMDIR/mentor/msim_setup.tcl

set QSYS_SIMDIR ./fp_sub_sim
source $QSYS_SIMDIR/mentor/msim_setup.tcl


dev_com
com

vlog gaussian_elim_compat_tb.sv fp_div.v fp_mult.v fp_sub.v gaussian_elim_tb.sv

set TOP_LEVEL_NAME gaussian_elim_tb
elab

add wave -position insertpoint \
    sim:/gaussian_elim_tb/CLOCK_50 \
    sim:/gaussian_elim_tb/mem_result_out \
    sim:/gaussian_elim_tb/done

run -a
