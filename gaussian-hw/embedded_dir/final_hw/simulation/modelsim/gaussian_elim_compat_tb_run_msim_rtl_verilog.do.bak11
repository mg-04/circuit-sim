transcript on
if ![file isdirectory verilog_libs] {
	file mkdir verilog_libs
}

vlib verilog_libs/altera_ver
vmap altera_ver ./verilog_libs/altera_ver
vlog -vlog01compat -work altera_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/altera_primitives.v}

vlib verilog_libs/lpm_ver
vmap lpm_ver ./verilog_libs/lpm_ver
vlog -vlog01compat -work lpm_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/220model.v}

vlib verilog_libs/sgate_ver
vmap sgate_ver ./verilog_libs/sgate_ver
vlog -vlog01compat -work sgate_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/sgate.v}

vlib verilog_libs/altera_mf_ver
vmap altera_mf_ver ./verilog_libs/altera_mf_ver
vlog -vlog01compat -work altera_mf_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/altera_mf.v}

vlib verilog_libs/altera_lnsim_ver
vmap altera_lnsim_ver ./verilog_libs/altera_lnsim_ver
vlog -sv -work altera_lnsim_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/altera_lnsim.sv}

vlib verilog_libs/cyclonev_ver
vmap cyclonev_ver ./verilog_libs/cyclonev_ver
vlog -vlog01compat -work cyclonev_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/mentor/cyclonev_atoms_ncrypt.v}
vlog -vlog01compat -work cyclonev_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/mentor/cyclonev_hmi_atoms_ncrypt.v}
vlog -vlog01compat -work cyclonev_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/cyclonev_atoms.v}

vlib verilog_libs/cyclonev_hssi_ver
vmap cyclonev_hssi_ver ./verilog_libs/cyclonev_hssi_ver
vlog -vlog01compat -work cyclonev_hssi_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/mentor/cyclonev_hssi_atoms_ncrypt.v}
vlog -vlog01compat -work cyclonev_hssi_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/cyclonev_hssi_atoms.v}

vlib verilog_libs/cyclonev_pcie_hip_ver
vmap cyclonev_pcie_hip_ver ./verilog_libs/cyclonev_pcie_hip_ver
vlog -vlog01compat -work cyclonev_pcie_hip_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/mentor/cyclonev_pcie_hip_atoms_ncrypt.v}
vlog -vlog01compat -work cyclonev_pcie_hip_ver {/tools/intel/intelFPGA/21.1/quartus/eda/sim_lib/cyclonev_pcie_hip_atoms.v}

if {[file exists rtl_work]} {
	vdel -lib rtl_work -all
}
vlib rtl_work
vmap work rtl_work

vlog -vlog01compat -work work +incdir+/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_div.vo}
vlog -vlog01compat -work work +incdir+/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_mult.vo}
vlog -vlog01compat -work work +incdir+/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_sub.vo}
vlog -vlog01compat -work work +incdir+/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/ram.v}
vlog -sv -work work +incdir+/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/test_div.sv}
vlog -sv -work work +incdir+/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/gaussian_elim_compat_tb.sv}
vlib fp_div
vmap fp_div fp_div
vcom -93 -work fp_div {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_div/dspba_library_package.vhd}
vlib fp_mult
vmap fp_mult fp_mult
vcom -93 -work fp_mult {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_mult/dspba_library_package.vhd}
vlib fp_sub
vmap fp_sub fp_sub
vcom -93 -work fp_sub {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_sub/dspba_library_package.vhd}
vcom -93 -work fp_div {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_div/dspba_library.vhd}
vcom -93 -work fp_div {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_div/fp_div_0002.vhd}
vcom -93 -work fp_mult {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_mult/dspba_library.vhd}
vcom -93 -work fp_mult {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_mult/fp_mult_0002.vhd}
vcom -93 -work fp_sub {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_sub/dspba_library.vhd}
vcom -93 -work fp_sub {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/fp_sub/fp_sub_0002.vhd}

vlog -sv -work work +incdir+/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw {/homes/user/stud/spring25/jt3577/circuit-sim/gaussian-hw/embedded_dir/final_hw/gaussian_elim_tb.sv}

vsim -t 1ps -L altera_ver -L lpm_ver -L sgate_ver -L altera_mf_ver -L altera_lnsim_ver -L cyclonev_ver -L cyclonev_hssi_ver -L cyclonev_pcie_hip_ver -L rtl_work -L work -L fp_div -L fp_mult -L fp_sub -voptargs="+acc"  gaussian_elim_tb

add wave *
view structure
view signals
run -all
