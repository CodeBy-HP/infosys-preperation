# Practice Problems Master Roadmap & Sheet Archive

This directory stores curated assessment sheets ([1.md](new_sheets/1.md)–[8.md](new_sheets/8.md)) organized into **7 topic-based subfolders** (`94 / 94` Completed), each with LeetCode-style problem specifications (`.md`) and compiled, assertion-verified C++17 implementations (`.cpp`).

## Sheet Overview

| Sheet | Source File | Problems | Exam Dates Covered |
| :---: | :--- | :---: | :--- |
| **Sheet 1** | [1.md](new_sheets/1.md) | P1 – P16 (`16`) | November 22, 2026 Offline Assessment |
| **Sheet 2** | [2.md](new_sheets/2.md) | P17 – P28 (`12`) | November 12, November 1, October 25 & October 11, 2026 |
| **Sheet 3** | [3.md](new_sheets/3.md) | P29 – P41 (`13`) | September 5–6, 2026 Round 2 Shifts 1 & 2 |
| **Sheet 4** | [4.md](new_sheets/4.md) | P42 – P47 (`6`) | July 26, February 8 & January 19, 2026 |
| **Sheet 5** | [5.md](new_sheets/5.md) | P48 – P54 (`7`) | August 31 & August 1, 2026 Online / On-Campus OAs |
| **Sheet 6** | [6.md](new_sheets/6.md) | P55 – P75 (`21`) | August 1–6 & July 2026 Virtual / HackWithInfy OAs |
| **Sheet 7** | [7.md](new_sheets/7.md) | P76 – P87 (`12`) | July 2026, Feb–Apr 2026 & Jul–Dec 2025 Assessments |
| **Sheet 8** | [8.md](new_sheets/8.md) | P88 – P94 (`7`) | Jan 2024 – Aug 2024 & Feb 2023 Assessments |

---

### 1. Greedy Algorithms (`greedy/` — 19 Problems)

| # | Sheet | Problem | Core Pattern & Complexity | Markdown | C++ Code |
| :---: | :---: | :--- | :--- | :---: | :---: |
| P1 | S1 | Cutting Strips into Equal Flag Pieces | Exact-Multiple Sorting Greedy ($O(N \log N)$) | [MD](greedy/01_cutting_strips_equal_flags.md) | [CPP](greedy/01_cutting_strips_equal_flags.cpp) |
| P4 | S1 | Panel Selection with Max Rating & Topic Cap | Partition Matroid Greedy / Branch & Bound ($O(N \log N)$) | [MD](greedy/04_panel_selection_max_rating_topic_cap.md) | [CPP](greedy/04_panel_selection_max_rating_topic_cap.cpp) |
| P7 | S1 | Planting Saplings in Capacity-Bounded Pots | Sorted Two-Pointer Matching ($O(N \log N + M \log M)$) | [MD](greedy/07_planting_saplings_bounded_pots.md) | [CPP](greedy/07_planting_saplings_bounded_pots.cpp) |
| P8 | S1 | Coffee Loyalty Stamps Bonus Distribution | Partial-Card Remainder Greedy ($O(N \log N)$) | [MD](greedy/08_coffee_loyalty_stamps.md) | [CPP](greedy/08_coffee_loyalty_stamps.cpp) |
| P14 | S1 | Metro Card Recharge Count Across Stations | Lazy Cap Top-Up ($O(N)$) / Max-Heap ($O(N \log N)$) | [MD](greedy/14_metro_card_recharge_count.md) | [CPP](greedy/14_metro_card_recharge_count.cpp) |
| P15 | S1 | Snake Draft Alternating Pair Selection | Descending Sort + Block Parity Formula ($O(N \log N)$) | [MD](greedy/15_snake_draft_alternating_pairs.md) | [CPP](greedy/15_snake_draft_alternating_pairs.cpp) |
| P17 | S2 | School Groups and Dual-Loading Coaches | Dual-Slot Simulation + Fuller Eviction ($O(N)$) | [MD](greedy/17_school_groups_dual_loading_coaches.md) | [CPP](greedy/17_school_groups_dual_loading_coaches.cpp) |
| P19 | S2 | Modified N Meetings & Two-Machine Scheduling | Gap Interval Greedy ($O(N \log N)$) + Subset-Sum DP | [MD](greedy/19_modified_n_meetings_two_machine_scheduling.md) | [CPP](greedy/19_modified_n_meetings_two_machine_scheduling.cpp) |
| P20 | S2 | Raising Movable Nails to Strictly Increasing Heights | Left-to-Right Tight Lower Bound ($O(N)$) | [MD](greedy/20_raising_movable_nails_strictly_increasing.md) | [CPP](greedy/20_raising_movable_nails_strictly_increasing.cpp) |
| P22 | S2 | Make Array Elements Distinct Within Increment Budget M | Sort + Bounded Bump Sweep ($O(N \log N)$) | [MD](greedy/22_make_array_distinct_increment_budget.md) | [CPP](greedy/22_make_array_distinct_increment_budget.cpp) |
| P25 | S2 | Hospital Patient Scheduling with Priority & Washing Breaks | Tiered SJF + Periodic Break Simulation ($O(N \log N)$) | [MD](greedy/25_hospital_patient_scheduling_washing_breaks.md) | [CPP](greedy/25_hospital_patient_scheduling_washing_breaks.cpp) |
| P26 | S2 | Relic Arrangement Under Position Deadlines | Deadline Sort + Min-Heap Eviction ($O(N \log N)$) | [MD](greedy/26_relic_arrangement_position_deadlines.md) | [CPP](greedy/26_relic_arrangement_position_deadlines.cpp) |
| P30 | S3 | Two-Station Processing with One B-Erasure | Johnson's Rule + Prefix/Suffix Makespan Max ($O(N \log N)$) | [MD](greedy/30_two_station_johnsons_rule_one_erasure.md) | [CPP](greedy/30_two_station_johnsons_rule_one_erasure.cpp) |
| P41 | S3 | Minimizing Maximum Lateness with One Task Removal | EDF Sort + Shifted Suffix Max Lateness ($O(N \log N)$) | [MD](greedy/41_minimize_max_lateness_one_removal.md) | [CPP](greedy/41_minimize_max_lateness_one_removal.cpp) |
| P49 | S5 | Array Floor-Division by 3 Under Adjacent Capacities | Bitmask Sliding Window over Sorted Chains ($O(N \log_3 V \log(N \log_3 V))$) | [MD](greedy/49_array_floor_div3_adjacent_capacities.md) | [CPP](greedy/49_array_floor_div3_adjacent_capacities.cpp) |
| P52 | S5 | Minimum Sum of Pairwise Abs Differences Across Halves | Sort Both Halves Independently ($O(N \log N)$) | [MD](greedy/52_min_sum_abs_diff_array_halves.md) | [CPP](greedy/52_min_sum_abs_diff_array_halves.cpp) |
| P55 | S6 | Strictly Increasing Array Divisible by 1-Based Index | Greedy Ceiling Sweep ($O(N)$) | [MD](greedy/55_strictly_increasing_divisible_by_index.md) | [CPP](greedy/55_strictly_increasing_divisible_by_index.cpp) |
| P63 | S6 | Two-City Scheduling & Max Product Increasing Subarray | Savings Sort ($O(N \log N)$) + Kadane Product ($O(N)$) | [MD](greedy/63_two_city_and_max_product_increasing_subarray.md) | [CPP](greedy/63_two_city_and_max_product_increasing_subarray.cpp) |
| P68 | S6 | Audio-Video Non-Overlapping Sync Intervals | Sort + Earliest-End Two Pointers ($O(M \log M + N \log N)$) | [MD](greedy/68_audio_video_sync_intervals.md) | [CPP](greedy/68_audio_video_sync_intervals.cpp) |

---

### 2. Stacks, Queues & Simulation (`stacks_and_queues/` — 3 Problems)

| # | Sheet | Problem | Core Pattern & Complexity | Markdown | C++ Code |
| :---: | :---: | :--- | :--- | :---: | :---: |
| P21 | S2 | Maximum Directory Navigation Depth | Counter Simulation (`currDepth`, `maxDepth`, $O(N)$) | [MD](stacks_and_queues/21_max_directory_navigation_depth.md) | [CPP](stacks_and_queues/21_max_directory_navigation_depth.cpp) |
| P31 | S3 | Sum of Subarray Ranges (DSU Disguise) | Monotonic Stack Max - Min Contributions ($O(N)$) | [MD](stacks_and_queues/31_sum_of_subarray_ranges.md) | [CPP](stacks_and_queues/31_sum_of_subarray_ranges.cpp) |
| P81 | S7 | Count Pairs Maximizing `GET(l, r) = min^2 * (r - l)` | Monotonic Decreasing Stack Visible Pairs ($O(N)$) | [MD](stacks_and_queues/81_count_pairs_max_get_monotonic_stack.md) | [CPP](stacks_and_queues/81_count_pairs_max_get_monotonic_stack.cpp) |

---

### 3. Arrays, Prefix Sweeps & Math (`arrays_and_math/` — 13 Problems)

| # | Sheet | Problem | Core Pattern & Complexity | Markdown | C++ Code |
| :---: | :---: | :--- | :--- | :---: | :---: |
| P2 | S1 | Max Sum of Cards from Both Ends (`<= R` Right) | Prefix-Suffix Sliding Replacement ($O(T)$, $O(1)$ Space) | [MD](arrays_and_math/02_max_sum_cards_both_ends.md) | [CPP](arrays_and_math/02_max_sum_cards_both_ends.cpp) |
| P6 | S1 | Minimum Tables for Couples and Singles | Closed-Form Ceiling Arithmetic ($O(1)$) | [MD](arrays_and_math/06_minimum_tables_couples_singles.md) | [CPP](arrays_and_math/06_minimum_tables_couples_singles.cpp) |
| P28 | S2 | Distinct GCDs of Subarrays with Sum Divisible by K | Compressed Suffix GCD + Rem Binary Search ($O(N \log V \log N)$) | [MD](arrays_and_math/28_distinct_gcds_subarrays_divisible_by_k.md) | [CPP](arrays_and_math/28_distinct_gcds_subarrays_divisible_by_k.cpp) |
| P29 | S3 | Circular Wheel Arc and Single Shim Replacement | Total Sum Deviation Sweep ($O(N)$) | [MD](arrays_and_math/29_circular_wheel_arc_shim_replacement.md) | [CPP](arrays_and_math/29_circular_wheel_arc_shim_replacement.cpp) |
| P33 | S3 | Metal Rod Expansion, Compression, or Neutral | Sign-Count Comparison Sweep ($O(N)$) | [MD](arrays_and_math/33_metal_rod_expansion_compression.md) | [CPP](arrays_and_math/33_metal_rod_expansion_compression.cpp) |
| P35 | S3 | Three Non-Overlapping Length-L Blocks | Sliding Window + Prefix/Suffix Max ($O(N)$) | [MD](arrays_and_math/35_three_non_overlapping_blocks.md) | [CPP](arrays_and_math/35_three_non_overlapping_blocks.cpp) |
| P37 | S3 | Subset Containing Key K Maximizing Max Minus Min | Sort + Anchored Two Pointers ($O(N \log N)$) | [MD](arrays_and_math/37_subset_containing_key_k_max_minus_min.md) | [CPP](arrays_and_math/37_subset_containing_key_k_max_minus_min.cpp) |
| P43 | S4 | Sum of Elements Matching Previous Frequency | Two-Pass Frequency Hash Map ($O(N)$) | [MD](arrays_and_math/43_sum_elements_matching_prev_frequency.md) | [CPP](arrays_and_math/43_sum_elements_matching_prev_frequency.cpp) |
| P44 | S4 | Max-Sum Subarray with Exact Prime Factors & AND <= X | SPF Sieve + 3-Pointer Bitwise Window ($O(V \log \log V + 30N)$) | [MD](arrays_and_math/44_max_sum_subarray_prime_factors_and.md) | [CPP](arrays_and_math/44_max_sum_subarray_prime_factors_and.cpp) |
| P58 | S6 | Maximum Valid Subset of Points (Window L and Mod K) | Residue Bucketing + Sort + Two Pointers ($O(N \log N)$) | [MD](arrays_and_math/58_max_valid_subset_window_l_mod_k.md) | [CPP](arrays_and_math/58_max_valid_subset_window_l_mod_k.cpp) |
| P69 | S6 | Perfect Combinations (`(A[i]&A[j])==0`, `(A[i]\|A[j])%3==0`) | 3-Remainder Sum Over Subsets (SOS) DP ($O(N + B \cdot 2^B)$) | [MD](arrays_and_math/69_perfect_combinations_sos_dp.md) | [CPP](arrays_and_math/69_perfect_combinations_sos_dp.cpp) |
| P73 | S6 | Minimum Sum of K-Term AP After One Swap | Dual Multiset Sliding AP Window ($O(N \log N)$) | [MD](arrays_and_math/73_min_sum_k_ap_one_swap.md) | [CPP](arrays_and_math/73_min_sum_k_ap_one_swap.cpp) |
| P86 | S7 | Array Partitioning with Subsegment Product >= X Divisors | SPF Sieve + Two Pointers + Prefix DP ($O(N \log V)$) | [MD](arrays_and_math/86_partition_product_x_divisors.md) | [CPP](arrays_and_math/86_partition_product_x_divisors.cpp) |

---

### 4. Strings & Pattern Matching (`strings/` — 6 Problems)

| # | Sheet | Problem | Core Pattern & Complexity | Markdown | C++ Code |
| :---: | :---: | :--- | :--- | :---: | :---: |
| P48 | S5 | Single Character Toggle to Minimize Adjacent Mismatches | Local Edge Delta Sweep ($O(N)$) | [MD](strings/48_single_char_toggle_min_mismatches.md) | [CPP](strings/48_single_char_toggle_min_mismatches.cpp) |
| P50 | S5 | Count Palindromic Subarrays with At Most K Imperfections | Center Expansion with Mismatch Cap ($O(N^2)$) | [MD](strings/50_count_palindromic_subarrays_k_imperfections.md) | [CPP](strings/50_count_palindromic_subarrays_k_imperfections.cpp) |
| P66 | S6 | ROT13-Toggling Edit Distance | 3D State Edit Distance DP ($O(NM)$) | [MD](strings/66_rot13_toggling_edit_distance.md) | [CPP](strings/66_rot13_toggling_edit_distance.cpp) |
| P74 | S6 | Anagram Repair (Asymmetric Vowel & Consonant Cost) | Frequency Surplus/Deficit Class Greedy ($O(N)$) | [MD](strings/74_anagram_repair_vowel_consonant_cost.md) | [CPP](strings/74_anagram_repair_vowel_consonant_cost.cpp) |
| P80 | S7 | Spiral Matrix & Palindrome Pairs Variant | Boundary Traversal + HashMap Split ($O(N L^2)$) | [MD](strings/80_spiral_matrix_and_palindrome_pairs.md) | [CPP](strings/80_spiral_matrix_and_palindrome_pairs.cpp) |
| P85 | S7 | Magical Berry Vine Bracelet (`(K + 1)P + KQ`) | Z-Algorithm + Difference Array ($O(N)$) | [MD](strings/85_magical_berry_vine_z_algo.md) | [CPP](strings/85_magical_berry_vine_z_algo.cpp) |

---

### 5. Dynamic Programming (`dynamic_programming/` — 38 Problems)

| # | Sheet | Problem | Core Pattern & Complexity | Markdown | C++ Code |
| :---: | :---: | :--- | :--- | :---: | :---: |
| P3 | S1 | Traveling Along Segments with Gear Changes | Left/Right Slope Sweep DP ($O(N \cdot G)$, $O(G)$ Space) | [MD](dynamic_programming/03_traveling_segments_gear_changes.md) | [CPP](dynamic_programming/03_traveling_segments_gear_changes.cpp) |
| P5 | S1 | Watching TV Shows with Cool-Down Gap | Take/Skip Cooldown DP ($O(N \cdot K)$ or $O(N)$) | [MD](dynamic_programming/05_watching_tv_shows_cooldown.md) | [CPP](dynamic_programming/05_watching_tv_shows_cooldown.cpp) |
| P9 | S1 | Weekly Task Partitioning with End-of-Week Flag | Greedy Farthest Cut / Sliding Prefix DP ($O(N)$) | [MD](dynamic_programming/09_weekly_task_partitioning_flag.md) | [CPP](dynamic_programming/09_weekly_task_partitioning_flag.cpp) |
| P10 | S1 | Min Cost String with Ban Pairs & Sponsor Char | State-Machine DP `dp[4][2]` ($O(N)$, $O(1)$ Space) | [MD](dynamic_programming/10_min_cost_string_ban_sponsor.md) | [CPP](dynamic_programming/10_min_cost_string_ban_sponsor.cpp) |
| P11 | S1 | Minimum Cost to Monitor Circular Towers | Cycle Breaking ($\le 5$ guards) + Linear DP ($O(N)$) | [MD](dynamic_programming/11_min_cost_monitor_circular_towers.md) | [CPP](dynamic_programming/11_min_cost_monitor_circular_towers.cpp) |
| P12 | S1 | Non-Adjacent Monomino Grid Tiling | Broken-Profile Column Bitmask DP ($O(C \cdot 3^R)$) | [MD](dynamic_programming/12_non_adjacent_monomino_tiling.md) | [CPP](dynamic_programming/12_non_adjacent_monomino_tiling.cpp) |
| P16 | S1 | Funnel Grid (Row DP with Range Queries) | Sparse Table RMQ ($O(RC \log C)$) / Monotonic Deque ($O(RC)$) | [MD](dynamic_programming/16_funnel_grid_range_dp.md) | [CPP](dynamic_programming/16_funnel_grid_range_dp.cpp) |
| P18 | S2 | Painting N Planks with Two Colors (A vs. B) | Streak DP ($O(NK)$) + Cost-Diff Greedy ($O(N \log N)$) | [MD](dynamic_programming/18_painting_planks_two_colors.md) | [CPP](dynamic_programming/18_painting_planks_two_colors.cpp) |
| P23 | S2 | Maximize Adjacent Connection GCDs by Flipping Machines | 2-State Linear Orientation DP ($O(N \log V)$) | [MD](dynamic_programming/23_maximize_adjacent_gcd_flipping_machines.md) | [CPP](dynamic_programming/23_maximize_adjacent_gcd_flipping_machines.cpp) |
| P24 | S2 | Longest Palindromic Subsequence with At Most 1 Mismatch | Interval DP `dp[l][r][2]` ($O(N^2)$) | [MD](dynamic_programming/24_lps_at_most_one_mismatch.md) | [CPP](dynamic_programming/24_lps_at_most_one_mismatch.cpp) |
| P27 | S2 | Maximum Non-Adjacent Sum with One-Time Coupler | 4-State Non-Empty Linear DP ($O(N)$, $O(1)$ Space) | [MD](dynamic_programming/27_max_non_adjacent_sum_one_coupler.md) | [CPP](dynamic_programming/27_max_non_adjacent_sum_one_coupler.cpp) |
| P32 | S3 | Minimum Cost to Reach End in At Most K Jumps | Monotone Convex Hull Trick Deque DP ($O(NK)$) | [MD](dynamic_programming/32_min_cost_k_jumps_cht.md) | [CPP](dynamic_programming/32_min_cost_k_jumps_cht.cpp) |
| P34 | S3 | Shipping Blocks with One-Time Waiver | 6-State Modified House Robber DP ($O(N)$, $O(1)$ Space) | [MD](dynamic_programming/34_shipping_blocks_one_time_waiver.md) | [CPP](dynamic_programming/34_shipping_blocks_one_time_waiver.cpp) |
| P36 | S3 | Alternating-Type Non-Overlapping Ticket Bookings | End-Time Sort + Binary Search DP ($O(N \log N)$) | [MD](dynamic_programming/36_alternating_type_ticket_bookings.md) | [CPP](dynamic_programming/36_alternating_type_ticket_bookings.cpp) |
| P38 | S3 | Starship Base Coordinates with One-Time Y-Power | 2-State Sequence DP ($O(N^2)$ / CDQ + Li Chao Tree) | [MD](dynamic_programming/38_starship_bases_one_time_y_power.md) | [CPP](dynamic_programming/38_starship_bases_one_time_y_power.cpp) |
| P39 | S3 | Minimum Substring Containing Alternating-Parity Subseq | Streaming Parity Best-Start DP ($O(\|S\| \cdot \|P\|)$) | [MD](dynamic_programming/39_min_substring_alternating_parity_subseq.md) | [CPP](dynamic_programming/39_min_substring_alternating_parity_subseq.cpp) |
| P40 | S3 | Barge Package Partitioning (`Weight * Count + Moor`) | 1D/1D Monge Deque + Binary Search ($O(N \log N)$) | [MD](dynamic_programming/40_barge_package_partitioning.md) | [CPP](dynamic_programming/40_barge_package_partitioning.cpp) |
| P45 | S4 | Maximum Gates Taken Across Two Arrays | Russian Doll 2D LIS ($O(N \log N)$) / Subsequence DP | [MD](dynamic_programming/45_max_gates_two_arrays_2d_lis.md) | [CPP](dynamic_programming/45_max_gates_two_arrays_2d_lis.cpp) |
| P51 | S5 | N×N Grid Paths Visiting All M Colors | Inclusion-Exclusion + 1D Grid DP ($O(2^m N^2)$) | [MD](dynamic_programming/51_grid_paths_visiting_all_m_colors.md) | [CPP](dynamic_programming/51_grid_paths_visiting_all_m_colors.cpp) |
| P53 | S5 | Binary Strings of Length N, No K 1s, Diff Ends | Prefix-Sum DP + Reversal Symmetry ($O(N)$) | [MD](dynamic_programming/53_binary_strings_no_k_ones_diff_ends.md) | [CPP](dynamic_programming/53_binary_strings_no_k_ones_diff_ends.cpp) |
| P54 | S5 | Min Cost K-Partition with Range + Endpoint Diff | Segment Cost Precompute + Partition DP ($O(N^2 K)$) | [MD](dynamic_programming/54_min_cost_k_partition_range_endpoint_diff.md) | [CPP](dynamic_programming/54_min_cost_k_partition_range_endpoint_diff.cpp) |
| P56 | S6 | Digit String Decoding with Even 2-Digit Rule | Modified Decode Ways Rolling DP ($O(N)$) | [MD](dynamic_programming/56_digit_decoding_even_two_digit.md) | [CPP](dynamic_programming/56_digit_decoding_even_two_digit.cpp) |
| P59 | S6 | Ways to Construct N from {1,3,4} No Repeats | 12×12 Matrix Exponentiation ($O(\log N)$) | [MD](dynamic_programming/59_ways_construct_n_no_consecutive_repeats.md) | [CPP](dynamic_programming/59_ways_construct_n_no_consecutive_repeats.cpp) |
| P60 | S6 | Minimum Interleaving Cost with K Magic Separators | 4D Interleaving DP ($O(NMK)$) | [MD](dynamic_programming/60_min_interleaving_cost_k_separators.md) | [CPP](dynamic_programming/60_min_interleaving_cost_k_separators.cpp) |
| P61 | S6 | Minimum Energy Transfer Across Bounded Channels | Binary-Split Bounded Knapsack ($O(N \sum \log \text{cnt})$) | [MD](dynamic_programming/61_min_energy_transfer_bounded_channels.md) | [CPP](dynamic_programming/61_min_energy_transfer_bounded_channels.cpp) |
| P62 | S6 | Maximum Profit with K Modulo-Aligned Intervals | End-Sort + Residue-Bucket Binary Search ($O(NK \log N)$) | [MD](dynamic_programming/62_max_profit_k_modulo_intervals.md) | [CPP](dynamic_programming/62_max_profit_k_modulo_intervals.cpp) |
| P64 | S6 | Bounded Array, Combination Sum IV & Stone Weight II | Binary Search + Order/Partition DP | [MD](dynamic_programming/64_bounded_array_combo_sum_stone_weight.md) | [CPP](dynamic_programming/64_bounded_array_combo_sum_stone_weight.cpp) |
| P65 | S6 | Frog Jump Fatigue & Opposite-Parity Stock Trading | 0-1 BFS ($O(N \sqrt{N})$) + 3-State Stock DP ($O(N)$) | [MD](dynamic_programming/65_frog_fatigue_and_opposite_parity_stocks.md) | [CPP](dynamic_programming/65_frog_fatigue_and_opposite_parity_stocks.cpp) |
| P67 | S6 | Same-Parity First & Last K-Partitions | Running-Parity Prefix Sum DP ($O(NK)$) | [MD](dynamic_programming/67_same_parity_k_partitions.md) | [CPP](dynamic_programming/67_same_parity_k_partitions.cpp) |
| P70 | S6 | Max Sum of K Alternating-Parity Elements at Dist D | Residue-Chain Alternating Window Sweep ($O(N)$) | [MD](dynamic_programming/70_max_sum_k_alternating_parity_dist_d.md) | [CPP](dynamic_programming/70_max_sum_k_alternating_parity_dist_d.cpp) |
| P71 | S6 | Longest Alternating-Sign Subarray from Two Arrays | Sign-Parity Linear DP ($O(N)$) | [MD](dynamic_programming/71_longest_alternating_sign_two_arrays.md) | [CPP](dynamic_programming/71_longest_alternating_sign_two_arrays.cpp) |
| P72 | S6 | Minimum Cost to Reach Step N with Cooldown | 2-State Jump Cooldown Rolling DP ($O(N)$) | [MD](dynamic_programming/72_min_cost_step_n_cooldown.md) | [CPP](dynamic_programming/72_min_cost_step_n_cooldown.cpp) |
| P76 | S7 | TriCore Yield Optimization (Groups >= 3, 3rd Smallest) | Length-`{3,4,5}` Bounded DP ($O(N)$) / $O(N^2)$ | [MD](dynamic_programming/76_tricore_yield_third_smallest.md) | [CPP](dynamic_programming/76_tricore_yield_third_smallest.cpp) |
| P78 | S7 | Alternating GCD (> g) and LCM (< l) Array Counting | Precomputed Directed Transition DP ($O(nE)$) | [MD](dynamic_programming/78_alternating_gcd_lcm_array_count.md) | [CPP](dynamic_programming/78_alternating_gcd_lcm_array_count.cpp) |
| P83 | S7 | Circular D-Blocking & Prime-Factor Mode K-Segments | Circular Branch DP + Mode Partition DP | [MD](dynamic_programming/83_circular_k_blocking_and_mode_segments.md) | [CPP](dynamic_programming/83_circular_k_blocking_and_mode_segments.cpp) |
| P88 | S8 | K-Perfectly Even Arrays (`XY - X - Y` Even) | Parity-State Adjacent Pair DP ($O(NK)$) | [MD](dynamic_programming/88_k_perfectly_even_arrays.md) | [CPP](dynamic_programming/88_k_perfectly_even_arrays.cpp) |
| P90 | S8 | Non-Decreasing MEX Subarray Partitions | Subarray MEX + Prefix-Sum DP ($O(N^2)$) | [MD](dynamic_programming/90_non_decreasing_mex_partitions.md) | [CPP](dynamic_programming/90_non_decreasing_mex_partitions.cpp) |
| P93 | S8 | Bob's Fuzzy Grid (`\|rowMax_i - rowMax_{i+1}\| <= X`) | Binary Exp Row Weights + Prefix-Sum DP ($O(NK + K \log M)$) | [MD](dynamic_programming/93_bobs_fuzzy_grid.md) | [CPP](dynamic_programming/93_bobs_fuzzy_grid.cpp) |

---

### 6. Graphs, Trees & DAGs (`graphs_and_dags/` — 10 Problems)

| # | Sheet | Problem | Core Pattern & Complexity | Markdown | C++ Code |
| :---: | :---: | :--- | :--- | :---: | :---: |
| P13 | S1 | Frog Jump Across Ponds (Height & Color) | Height-Sorted Top-2 Distinct Color DP ($O(N \log N)$) | [MD](graphs_and_dags/13_frog_jump_across_ponds.md) | [CPP](graphs_and_dags/13_frog_jump_across_ponds.cpp) |
| P42 | S4 | Edge Parity Graph Queries | Bipartite Kruskal Reconstruction Tree + LCA ($O((N+M+Q) \log N)$) | [MD](graphs_and_dags/42_edge_parity_graph_queries.md) | [CPP](graphs_and_dags/42_edge_parity_graph_queries.cpp) |
| P46 | S4 | 2D Centroid and Transaction States Max Score | Centroid Precompute + DAG Topological DP ($O(V + E)$) | [MD](graphs_and_dags/46_2d_centroid_transaction_states_dp.md) | [CPP](graphs_and_dags/46_2d_centroid_transaction_states_dp.cpp) |
| P47 | S4 | Tree M-Node Bit-Coverage Score Maximization | Tree Knapsack + Bitmask OR DP ($O(N M^2 4^B)$) | [MD](graphs_and_dags/47_tree_m_node_bit_coverage_dp.md) | [CPP](graphs_and_dags/47_tree_m_node_bit_coverage_dp.cpp) |
| P57 | S6 | Longest Strictly Increasing Path in N×M Matrix | Memoized DFS on Implicit DAG ($O(NM)$) | [MD](graphs_and_dags/57_longest_increasing_path_matrix.md) | [CPP](graphs_and_dags/57_longest_increasing_path_matrix.cpp) |
| P77 | S7 | Shortest Path with Optional One-Time VIP Pass | 3-State Dijkstra ($O((V + E) \log V)$) | [MD](graphs_and_dags/77_shortest_path_one_time_vip_pass.md) | [CPP](graphs_and_dags/77_shortest_path_one_time_vip_pass.cpp) |
| P79 | S7 | Length-K Paths Under Cyclically Row-Shifting Matrix | Periodic Matrix Exponentiation ($O(n^4 + n^3 \log(K/n))$) | [MD](graphs_and_dags/79_k_paths_cyclic_row_shift_matrix.md) | [CPP](graphs_and_dags/79_k_paths_cyclic_row_shift_matrix.cpp) |
| P87 | S7 | Kingdom of Eldoria — Prime Connected Realms | Iterative Subtree-Bounded Tree Knapsack ($O(N^2)$) | [MD](graphs_and_dags/87_kingdom_eldoria_prime_realms_tree_dp.md) | [CPP](graphs_and_dags/87_kingdom_eldoria_prime_realms_tree_dp.cpp) |
| P89 | S8 | Permutation Swaps Maximizing Longest Simple Path | Functional Graph Cycle Decomposition ($O(N)$) | [MD](graphs_and_dags/89_permutation_swaps_longest_simple_path.md) | [CPP](graphs_and_dags/89_permutation_swaps_longest_simple_path.cpp) |
| P91 | S8 | Min Ops to Move 1 via Size-K Reversals (LC 2612) | Parity-Split Ordered Set BFS ($O(N \log N)$) | [MD](graphs_and_dags/91_min_ops_size_k_reversals_bfs.md) | [CPP](graphs_and_dags/91_min_ops_size_k_reversals_bfs.cpp) |

---

### 7. Segment Trees, Fenwick Trees & Range Queries (`data_structures/` — 5 Problems)

| # | Sheet | Problem | Core Pattern & Complexity | Markdown | C++ Code |
| :---: | :---: | :--- | :--- | :---: | :---: |
| P75 | S6 | Modified House Robber with Min Profit Diff D | Delayed-Insert Max Segment Tree ($O(N \log N)$) | [MD](data_structures/75_house_robber_min_diff_segtree.md) | [CPP](data_structures/75_house_robber_min_diff_segtree.cpp) |
| P82 | S7 | Min Permutation Inversions After Deleting Subarray <= K | Dual Fenwick Tree Sliding Window ($O(N \log N)$) | [MD](data_structures/82_min_inversions_delete_subarray_k.md) | [CPP](data_structures/82_min_inversions_delete_subarray_k.cpp) |
| P84 | S7 | Range Add/Assign/Sum with Perfect-Square Checkpoints | Dual-Tag Lazy Segment Tree ($O((N + Q) \log N)$) | [MD](data_structures/84_range_ops_perfect_square_segtree.md) | [CPP](data_structures/84_range_ops_perfect_square_segtree.cpp) |
| P92 | S8 | Cyclic Card Extraction in Increasing Order (`1..n`) | Fenwick Tree Cyclic Arc Sum ($O(N \log N)$) | [MD](data_structures/92_cyclic_card_extraction_bit.md) | [CPP](data_structures/92_cyclic_card_extraction_bit.cpp) |
| P94 | S8 | Tree Heights & Smart Tractor Fertilizer Operations | Range-Add BIT + `__int128` Offset Rebase ($O((N+M) \log N)$) | [MD](data_structures/94_tractor_fertilizer_bit.md) | [CPP](data_structures/94_tractor_fertilizer_bit.cpp) |
