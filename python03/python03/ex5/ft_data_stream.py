import random
import typing


def gen_event() -> typing.Generator[tuple[str, str]]:
    names = ["alice", "bob", "charlie", "dylan"]
    actions = ["run", "eat", "sleep", "grab",
               "move", "climb", "swim", "release"]
    for _ in range(1000):
        yield (random.choice(names), random.choice(actions))


def consume_event(event_list: list[tuple[str, str]]
                  ) -> typing.Generator[tuple[str, str]]:
    while event_list:
        index = random.randrange(0, len(event_list))
        event_to_remove = event_list[index]
        del event_list[index]
        yield event_to_remove


if __name__ == "__main__":
    print("=== Game Data Stream Processor ===")
    generator = gen_event()
    for i in range(1000):
        current = next(generator)
        print(f"Event {i}: Player {current[0]} did action {current[1]}")

    event_list: list[tuple[str, str]] = []
    generator2 = gen_event()
    for _ in range(10):
        event_list = event_list + [next(generator2)]
    print(f"Built list of 10 events: {event_list}")

    for event in consume_event(event_list):
        print(f"Got event from list: {event}")
        print(f"Remains in list: {event_list}")
