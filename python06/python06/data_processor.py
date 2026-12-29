from abc import ABC, abstractmethod
from typing import Any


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
                          for i in (data if isinstance(data, list) else [data]))

if __name__ == "__main__":
    print("=== Code Nexus - Data Processor ===")

    print("\nTesting Numeric Processor...")
    num_p = NumericProcessor()
    print(f" Trying to validate input '42': {num_p.validate(42)}")
    print(f" Trying to validate input 'Hello': {num_p.validate("Hello")}")
    print(" Test invalid ingestion of string 'foo' without prior validation:")
    try:
        print(f" Got exception: {num_p.ingest("foo")}")
    except Exception as e:
        print(f" Got exception: {e}")
    print(" Processing data: [1, 2, 3, 4, 5]")
    num_p.ingest([1, 2, 3, 4, 5])
    print(" Extracting 3 values...")
    print(f" Numeric value 0: {num_p.output()[1]}")
    print(f" Numeric value 1: {num_p.output()[1]}")
    print(f" Numeric value 2: {num_p.output()[1]}")

    print("\nTesting Text Processor...")
    text_p = TextProcessor()
    print(f" Trying to validate input '42': {text_p.validate(42)}")
    print(" Processing data: ['Hello', 'Nexus', 'World']")
    text_p.ingest(['Hello', 'Nexus', 'World'])
    print(" Extracting 1 value...")
    print(f" Text value 0: {text_p.output()[1]}")   

    print("\nTesting Log Processor...")
    log_p = LogProcessor()
    print(f" Trying to validate input 'Hello': {log_p.validate("Hello")}")
    print(" Processing data: [{'log_level': 'NOTICE', 'log_message': "
          "'Connection to server'}, {'log_level': 'ERROR', "
          "'log_message': 'Unauthorized access!!'}]")
    log_p.ingest([{'log_level': 'NOTICE',
                      'log_message': 'Connection to server'},
                     {'log_level': 'ERROR',
                      'log_message': 'Unauthorized access!!'}])
    print(" Extracting 2 values...")
    print(f" Log entry 0: {log_p.output()[1]}")
    print(f" Log entry 1: {log_p.output()[1]}")

    
    
    






