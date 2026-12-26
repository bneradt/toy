#include <cassert>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>

constexpr char
get_next_color(const char c)
{
  switch (c) {
  case 'r':
    return 'o';
  case 'o':
    return 'y';
  case 'y':
    return 'g';
  case 'g':
    return 'b';
  case 'b':
    return 'v';
  case 'v':
    return 'r';
  }
  return 'r';
}

class Color {
public:
  Color(char c)
    : m_color{c}
  {}

  Color *
  set_next(Color *next)
  {
    m_next = next;
    return next;
  }

  std::pair<Color const*, unsigned>
  walk(char desired_color) const
  {
    assert(m_next != nullptr);
    Color const *final = m_next;
    unsigned step_count = 1;
    while (final->m_color != desired_color) {
      final = final->m_next;
      ++step_count;
      assert(final != nullptr);
      assert(step_count <= 6);
    }
    return std::make_pair(final, step_count);
  }

private:
  char const m_color;
  Color *m_next = nullptr;
};

class Ring
{
public:
  Ring()
    : m_head{new Color{'r'}}
    , m_current{m_head}
  {
    // Construct the ring.
    char next_char = 'r';
    Color *this_color = m_head;

    do {
      next_char = get_next_color(next_char);
      auto* next_color = new Color{next_char};
      this_color = this_color->set_next(next_color);

      if (next_char == 'v') {
        next_color->set_next(m_head);
        break;
      }
    } while (next_char != 'v');
  }

  unsigned walk(char next_char)
  {
    auto const [destination, num_steps_taken] = m_current->walk(next_char);
    m_num_total_steps += num_steps_taken;
    m_current = destination;
    return num_steps_taken;
  }

  unsigned get_total_steps() const
  {
    return m_num_total_steps;
  }

private:
  unsigned m_num_total_steps = 0;
  Color *m_head = nullptr;
  Color const *m_current = nullptr;
};

std::string
read_program(char const *filename)
{
  std::ifstream file{filename};
  if (!file) {
    std::cerr << "Could not read from: " << filename << std::endl;
    return std::string{};
  }

  std::string program;
  while (std::getline(file, program)) {
    if (program.empty()) {
      std::cerr << "Empty line. First line should be the program." << std::endl;
    }
    return program;
  }

  std::cerr << "Didn't exist read_program where expected...after loop." << std::endl;
  return std::string{};
}

void
test()
{
  Ring ring1;
  assert(ring1.walk('o') == 1);
  assert(ring1.walk('b') == 3);
  assert(ring1.walk('b') == 6);
  assert(ring1.walk('v') == 1);
  assert(ring1.walk('b') == 5);

  Ring ring2;
  ring2.walk('r');
  ring2.walk('o');
  ring2.walk('y');
  ring2.walk('g');
  ring2.walk('b');
  ring2.walk('v');
  assert(ring2.get_total_steps() == 11);

  Ring ring3;
  ring3.walk('v');
  ring3.walk('b');
  ring3.walk('g');
  ring3.walk('y');
  ring3.walk('o');
  ring3.walk('r');
  assert(ring3.get_total_steps() == 30);

  Ring ring4;
  ring4.walk('v');
  ring4.walk('v');
  ring4.walk('v');
  ring4.walk('v');
  ring4.walk('v');
  ring4.walk('v');
  assert(ring4.get_total_steps() == 35);
}

int
main(int argc, char **argv)
{
  test();

  if (argc != 2) {
    std::cerr << "Must provide filename." << std::endl;
    return 1;
  }

  char const *filename = argv[1];
  auto const program = read_program(filename);

  Ring ring;
  for (char const c: program) {
    ring.walk(c);
  }

  std::cout << "Number of steps taken: " << ring.get_total_steps() << std::endl;
  return 0;
}
