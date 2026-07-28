# frozen_string_literal: true

require "open3"

# One representative observable result per completed chapter.
expectations = {
  "03_sequence_list" => "[4, 9, 7, 2]",
  "04_linked_list" => "5 -> 20",
  "05_stack" => "30",
  "06_queue" => "10",
  "07_string" => "algorithm 长度为 9",
  "08_search" => "二分查找 23：5",
  "09_basic_sort" => "1 2 4 5 8",
  "10_advanced_sort" => "1 2 3 4 5 6 7 8",
  "11_recursion" => "3^10 = 59049",
  "12_dynamic_hash_table" => "42 -> 1764",
  "13_binary_tree_problems" => "公共祖先：2",
  "14_binary_search_tree" => "删除 5：成功",
  "15_heap" => "1 2 5 6 8",
  "16_graph_problems" => "可拓扑排序：是",
  "17_shortest_path_mst" => "最小生成树权重",
  "18_two_pointers_window" => "窗口最大和：22",
  "19_greedy" => "41 最少使用",
  "20_dynamic_programming" => "3x4 路径=10",
  "21_comprehensive_review" => "最大收益：5"
}

expectations.each do |program, expected|
  path = File.join("build", "bin", program)
  output, error, status = Open3.capture3(path)
  output.force_encoding(Encoding::UTF_8)
  error.force_encoding(Encoding::UTF_8)
  abort("#{program} failed: #{error}") unless status.success?
  next if output.include?(expected)

  abort("#{program}: expected #{expected.inspect}, got #{output.inspect}")
end

puts "Representative chapter outputs passed."
