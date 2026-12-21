class Plant:
    def __init__(self, name: str, height: float, age: int) -> None:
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
        
    def get_growth(self) -> float:
        return (self._height - self._original_height)

if __name__ == "__main__":
    print("=== Garden Plant Growth ===")
    rose = Plant("rose", 25.0, 30)
    rose.show()
    for i in range(1, 8):
        rose.grow()
        rose.age()
        print(f"=== Day {i} ===")
        rose.show()
    print(f"Growth this week: {rose.get_growth():.1f}cm")
    