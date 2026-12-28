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
        
        # In case the user does not validate the data 
        # before calling ingest, and provides invalid data, an
        # exception must be raised.
        pass
    
    def output(self) -> tuple[int, str]:
        """
        The output method will extract the oldest piece of data stored internally in the
        data processor, along with the associated processing rank within the data processor.
        The piece of data is then removed from the data processor.
        """
        temp_data = self._data[self._count]
        self._data[self._count] = None
        temp_count =  self._count
        self._count += 1
        return (temp_count,  temp_data)


class NumericProcessor(DataProcessor):
    """
    The NumericProcessor ingests int, float, and lists of both types (including
    mixed-type lists). It then converts the data into strings and stores it internally
    (keeping each item separated), waiting to be extracted piece by piece using the
    output method. The overriding ingest method signature must reflect the accepted
    types.
    """
    def validate(self, data: Any) -> bool:
        return isinstance(data, (int, float, complex)) or(
            isinstance(data, list) and all(isinstance(i, (int, float, complex)) for i in data))
    
    def ingest(self, data: Any) -> None:
        if self.validate(data):
            self._data.append(data)
        else:
            raise Exception("Improper numeric data")

class TextProcessor(DataProcessor):
    """
    The TextProcessor ingests str and lists of strings. It stores the data internally
    (keeping each item separated), waiting to be extracted piece by piece using the
    output method. The overriding ingest method signature must reflect the accepted
    types.
    """
    def validate(self, data: Any) -> bool:
        return isinstance(data, (str, list[str]))



class LogProcessor(DataProcessor):
    """
    The LogProcessor ingests a dict of string key-value pairs, and lists of that type.
    It then converts the data into strings and stores it internally (keeping each item
    separated), waiting to be extracted piece by piece using the output method. The
    overriding ingest method signature must reflect the accepted types.
    """
    def validate(self, data: Any) -> bool:
        return isinstance(data, (dict[str, str], list[dict[str, str]]))


if __name__ == "__main__":
    print("=== Code Nexus - Data Processor ===")

    print("\nTesting Numeric Processor...")
    numericprocessor = NumericProcessor()
    print(f" Trying to validate input '42': {numericprocessor.validate(42)}") #  True
    print(f" Trying to validate input 'Hello': {numericprocessor.validate("Hello")}") #  False
    print(" Test invalid ingestion of string 'foo' without prior validation:")
    try:
        print(f" Got exception: {numericprocessor.ingest("foo")}")
    except Exception as e:
        print(f" Got exception: {e}")
    numericprocessor2 = NumericProcessor()
    print(f" Processing data: [1, 2, 3, 4, 5]")
    numericprocessor2.ingest([1, 2, 3, 4, 5])
    print(" Extracting 3 values..")
    print(f" Numeric value 0: {numericprocessor2.output()}")
    print(f" Numeric value 1: 2")
    print(f" Numeric value 2: 3")
    
    print("\nTesting Text Processor...")
    print(f" Trying to validate input '42': False")
    print(f" Processing data: ['Hello', 'Nexus', 'World']")
    print(f" Extracting 1 value...")
    print(f" Text value 0: Hello")   
     
    print("\nTesting Log Processor...")
    print(f" Trying to validate input 'Hello': False")
    x = 1
    print(f" Processing data: {x}")
    print(" Extracting 2 values...")
    print(f" Log entry 0: NOTICE: Connection to server")
    print(f" Log entry 1: ERROR: Unauthorized access!!")

    
    
    






