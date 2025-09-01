#include <mockturtle/algorithms/and_forest_synthesis.hpp>
#include <mockturtle/io/write_verilog.hpp>
#include <mockturtle/networks/aig.hpp>
#include <iostream>

#include <fmt/core.h>

int main()
{
  mockturtle::and_forest_syn_params ps;
  ps.num_vars = 4u;
  ps.conflict_limit = 0u;
  ps.verbose = true;

  for ( uint8_t solving_mode_ind = 0u; solving_mode_ind < 2u; ++solving_mode_ind )
  {
    mockturtle::Solving_mode current_mode;
    switch ( solving_mode_ind )
    {
      // case 0u: current_mode = mockturtle::Solving_mode::Normal; break;
      // case 1u: current_mode = mockturtle::Solving_mode::Qubit; break;
      // case 2u: current_mode = mockturtle::Solving_mode::Qubit_step; break;
      // case 3u: current_mode = mockturtle::Solving_mode::Step; break;
      case 0u: current_mode = mockturtle::Solving_mode::Qubit; break;
      case 1u: current_mode = mockturtle::Solving_mode::Step; break;
      default: continue;
    }

    ps.solving_mode = current_mode;
    fmt::print( "[i] Synthesizing exact AND forest in {} mode...\n", get_mode_name( current_mode ) );

    mockturtle::and_forest_syn_stats st;
    const auto ntk = mockturtle::and_forest_exact_synthesis<mockturtle::aig_network, bill::solvers::bsat2>( ps, &st );

    const std::string filename = fmt::format( "../experiments/benchmarks/exact_and_forest_{}_{}.v", ps.num_vars, get_mode_name( current_mode ) );
    mockturtle::write_verilog( ntk, filename );
    fmt::print( "[i] Saved to: {}\n\n", filename );
  }

  return 0;
}
