#pragma once

namespace p3a::poi {
enum class Kind { Exit, Person, Shop, Door, Thing, Enemy, Event, Fragment, Way };
// List order (keys 1 to 6). The right stick adds All at the top of the wheel.
enum class Cat { All = -1, Exits, Things, Events, Shadows, People, Shops, Count };

// Navigation still distinguishes a door you check from an exit you can walk into.
// The list, the right stick and sonar treat both as exits.
constexpr Kind review_kind(Kind kind) { return kind == Kind::Door ? Kind::Exit : kind; }

constexpr bool in_category(Kind kind, bool objective, Cat c) {
  switch (c) {
    case Cat::All: return true;
    case Cat::Exits: return review_kind(kind) == Kind::Exit || kind == Kind::Way;
    case Cat::People: return kind == Kind::Person;
    case Cat::Shops: return kind == Kind::Shop;
    case Cat::Things: return kind == Kind::Thing || kind == Kind::Fragment;   // a fragment is an object with its own sound
    case Cat::Events: return kind == Kind::Event || objective;   // the objective's mark too, in its own category as well
    case Cat::Shadows: return kind == Kind::Enemy;
    default: return false;
  }
}
}  // namespace p3a::poi
