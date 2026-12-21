class Plant:
    def __init__(self, name: str, height: float, age: int) -> None:
        self._name = name.capitalize()
        self._height = height
        self._age = age
        
    def show(self) -> None:
        print(f"{self._name}: {self._height}cm, {self._age} days old")

if __name__ == "__main__":
    rose = Plant("rose", 25, 30)
    sunflower = Plant("sunflower", 80, 45)
    cactus = Plant("cactus", 15, 120)
    print("=== Garden Pant Registry ===")
    rose.show()
    sunflower.show()
    cactus.show()
    
        