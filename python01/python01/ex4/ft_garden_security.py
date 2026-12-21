class Plant:
    def __init__(self, name: str, height: float, age: int) -> None:
        if height < 0:
            height = 0
            print("Error, height can't be negative")
        if age < 0:
            age = 0
            print("Error, age can't be negative")
        self._name = name.capitalize()
        self._height = height
        self._age = age
        self._original_height = height
        
    def show(self) -> None:
        print(f"{self._name}: {self._height:.1f}cm, {self._age} days old")
        
    def grow(self) -> None:
        self._height = self._height + 0.8
        
    def age(self) -> None:
        self._age = self._age + 1
    
    def set_height(self, new_height: float) -> None:
        if new_height < 0:
            print(f"{self._name}: Error, height can't be negative")
            print("Height update rejected")
            return
        self._height = new_height
        
    def set_age(self, new_age: int) -> None:
        if new_age < 0:
            print(f"{self._name}: Error, age can't be negative")
            print("Age update rejected")
            return
        self._age = new_age
        
    def get_height(self) -> float:
        return self._height
        
    def get_age(self) -> int:
        return self._age
        
    def get_growth(self) -> float:
        return (self._height - self._original_height)


if __name__ == "__main__":
    print("=== Garden Security System ===")
    rose = Plant("rose", 15.0, 10)
    print("Plant created: ", end = "")
    rose.show()
    print()
    rose.set_height(25)
    print(f"Height updated: {rose.get_height()}cm")
    rose.set_age(30)
    print(f"Age updated: {rose.get_age()} days")
    print()
    rose.set_height(-1)
    rose.set_age(-1)
    print()
    print("Current state: ", end = "")
    rose.show()
    