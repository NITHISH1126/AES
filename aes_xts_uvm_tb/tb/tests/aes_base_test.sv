class aes_base_test extends uvm_test;

aes_env env;

`uvm_component_utils(aes_base_test)

function void build_phase(uvm_phase phase);

 env = aes_env::type_id::create("env",this);

endfunction

task run_phase(uvm_phase phase);

 axi_basic_seq seq;

 phase.raise_objection(this);

 seq = axi_basic_seq::type_id::create("seq");

 seq.start(env.m_agent.seqr);

 phase.drop_objection(this);

endtask

endclass