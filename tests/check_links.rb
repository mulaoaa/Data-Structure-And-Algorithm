# frozen_string_literal: true

# Verify every local Markdown link. External URLs are intentionally skipped.
Dir.glob("**/*.md").each do |file|
  content = File.read(file, encoding: "UTF-8")
  content.scan(/\[[^\]]*\]\(([^)#]+)(?:#[^)]*)?\)/).flatten.each do |link|
    next if link.match?(%r{\A(?:https?://|mailto:)})

    target = File.expand_path(link, File.dirname(file))
    abort("Broken Markdown link: #{file} -> #{link}") unless File.exist?(target)
  end
end

puts "Markdown links passed."
