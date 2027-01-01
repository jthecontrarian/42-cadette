from abc import ABC, abstractmethod
from typing import Any, Protocol


class DataProcessor(ABC):

    def __init__(self) -> None:
        self._data: list[Any] = []
        self._count: int = 0

    @abstractmethod
    def validate(self, data: Any) -> bool:
        pass

    @abstractmethod
    def ingest(self, data: Any) -> None:
        pass

    def output(self) -> tuple[int, str]:
        value = self._data.pop(0)
        rank = self._count
        self._count += 1
        return rank, value


class NumericProcessor(DataProcessor):

    def validate(self, data: Any) -> bool:
        return all(isinstance(i, (int, float)) and not isinstance(i, bool)
                   for i in (data if isinstance(data, list) else [data]))

    def ingest(self, data: int | float | list[int | float]) -> None:
        if not self.validate(data):
            raise Exception("Improper numeric data")
        self._data.extend([str(i) for i in
                           (data if isinstance(data, list) else [data])])


class TextProcessor(DataProcessor):

    def validate(self, data: Any) -> bool:
        return all(isinstance(i, (str))
                   for i in (data if isinstance(data, list) else [data]))

    def ingest(self, data: str | list[str]) -> None:
        if not self.validate(data):
            raise Exception("Improper text data")
        self._data.extend([i for i in
                           (data if isinstance(data, list) else [data])])


class LogProcessor(DataProcessor):

    def validate(self, data: Any) -> bool:
        return all(
            isinstance(i, dict)
            and {"log_level", "log_message"} <= i.keys()
            and all(isinstance(k, str) and isinstance(v, str)
                    for k, v in i.items())
            for i in (data if isinstance(data, list) else [data]))

    def ingest(self, data: dict[str, str] | list[dict[str, str]]) -> None:
        if not self.validate(data):
            raise Exception("Improper log data")
        self._data.extend(f"{i['log_level']}: {i['log_message']}"
                          for i in
                          (data if isinstance(data, list) else [data]))


class DataStream():

    def __init__(self) -> None:
        self._processors: list[DataProcessor] = []

    def register_processor(self, proc: DataProcessor) -> None:
        if any(type(proc) is type(p) for p in self._processors):
            return
        self._processors.append(proc)

    def process_stream(self, stream: list[Any]) -> None:
        for i in stream:
            for processor in self._processors:
                if processor.validate(i):
                    processor.ingest(i)
                    break
            else:
                print("DataStream error - Can't process element in stream: "
                      f"{i}")

    def print_processors_stats(self) -> None:
        print("== DataStream statistics ==")
        if not self._processors:
            print("No processor found, no data")
            return
        for processor in self._processors:
            name = type(processor).__name__.replace("Processor", " Processor")
            remaining = len(processor._data)
            total = processor._count + remaining
            print(f"{name}: total {total} items processed, "
                  f"remaining {remaining} on processor")

    def output_pipeline(self, nb: int, plugin: ExportPlugin) -> None:
        for processor in self._processors:
            temp_list: list[Any] = []
            for _ in range(nb):
                try:
                    temp_list.append(processor.output())
                except IndexError:
                    break
            plugin.process_output(temp_list)


class ExportPlugin(Protocol):

    def process_output(self, data: list[tuple[int, str]]) -> None:
        ...


class PluginCSV():

    def process_output(self, data: list[tuple[int, str]]) -> None:
        print("CSV Output:")
        for i in data:
            try:
                print(f"{i[1]}", end="")
                if i != data[-1]:
                    print(",", end="")
            except IndexError:
                pass
        print("")


class PluginJSON():

    def process_output(self, data: list[tuple[int, str]]) -> None:
        print("CSV Output:")
        print("{", end="")
        for i in data:
            try:
                print(f"\"item_{i[0]}\": \"{i[1]}\"", end="")
                if i != data[-1]:
                    print(", ", end="")
            except IndexError:
                pass
        print("}")


if __name__ == "__main__":
    print("=== Code Nexus - Data Pipeline ===")

    print("\nInitialize Data Stream...\n")
    data_stream = DataStream()
    data_stream.print_processors_stats()

    print("\nRegistering Processors\n")
    num_proc = NumericProcessor()
    text_proc = TextProcessor()
    log_proc = LogProcessor()
    data_stream.register_processor(num_proc)
    data_stream.register_processor(text_proc)
    data_stream.register_processor(log_proc)

    data = ['Hello world',
            [3.14, -1, 2.71],
            [{'log_level': 'WARNING',
              'log_message': 'Telnet access! Use ssh instead'},
             {'log_level': 'INFO',
              'log_message': 'User wil is connected'}],
            42,
            ['Hi', 'five']]
    print(f"Send first batch of data on stream: {data}\n")
    data_stream.process_stream(data)
    data_stream.print_processors_stats()

    print("\nSend 3 processed data from each processor to a CSV plugin:")
    export_csv_plugin = PluginCSV()
    data_stream.output_pipeline(3, export_csv_plugin)
    print()

    data_stream.print_processors_stats()
    print()

    data = [21,
            ['I love AI', 'LLMs are wonderful', 'Stay healthy'],
            [{'log_level': 'ERROR',
              'log_message': '500 server crash'},
             {'log_level': 'NOTICE',
              'log_message': 'Certificate expires in 10 days'}],
            [32, 42, 64, 84, 128, 168],
            'World hello']
    print(f"Send another batch of data: {data}\n")
    data_stream.process_stream(data)
    data_stream.print_processors_stats()
    print()

    print("Send 5 processed data from each processor to a JSON plugin:")
    export_json_plugin = PluginJSON()
    data_stream.output_pipeline(5, export_json_plugin)
    print()

    data_stream.print_processors_stats()
