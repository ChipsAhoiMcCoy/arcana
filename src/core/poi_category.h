#pragma once

namespace p3a::poi {
enum class Kind { Exit, Person, Shop, Door, Thing, Enemy, Event, Fragment, Way };
// List order (keys 1 to 7). The right stick adds All at the top of the wheel.
enum class Cat { All = -1, Exits, Things, Events, Shadows, People, Shops, Doors, Count };

constexpr bool in_category(Kind kind, bool objective, Cat c) {
  switch (c) {
    case Cat::All: return true;
    case Cat::Exits: return kind == Kind::Exit || kind == Kind::Way;
    case Cat::Doors: return kind == Kind::Door;
    case Cat::People: return kind == Kind::Person;
    case Cat::Shops: return kind == Kind::Shop;
    case Cat::Things: return kind == Kind::Thing || kind == Kind::Fragment;   // a fragment is an object with its own sound
    case Cat::Events: return kind == Kind::Event || objective;   // the objective's mark too, in its own category as well
    case Cat::Shadows: return kind == Kind::Enemy;
    default: return false;
  }
}
}  // namespace p3a::poi
