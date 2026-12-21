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

class Flower(Plant):
    def __init__(self, name: str, height: float, age: int, color: str) -> None:
        super().__init__(name, height, age)
        self._color = color
        self._is_bloom = False
    
    def show(self) -> None:
        super().show()
        print(f" Color: {self._color}")
        if self._is_bloom:
            print(f" {self._name} is blooming beautifully!")
        else:
            print(f" {self._name} has not bloomed yet")

    def bloom(self) -> None:
        self._is_bloom = True
    
class Tree(Plant):
    def __init__(self, name: str, height: float, age: int, trunk_diameter: float) -> None:
        super().__init__(name, height, age)
        self._trunk_diameter = trunk_diameter
        self._has_shade = False
    
    def show(self) -> None:
        super().show()
        print(f" Trunk diameter: {self._trunk_diameter:.1f}cm")

    def produce_shade(self) -> None:
        print(f"Tree {self._name} now produces a shade of {self._height} long and {self._trunk_diameter} wide.")
        self._has_shade = True

class Vegetable(Plant):
    def __init__(self, name: str, height: float, age: int, harvest_season: str, nutirtional_value: float = 0) -> None:
        super().__init__(name, height, age)
        self._harvest_season = harvest_season
        self._nutirtional_value = nutirtional_value
    
    def show(self) -> None:
        super().show()
        print(f" Harvest season: {self._harvest_season}")
        print(f" Nutritional value: {round(self._nutirtional_value)}")

    def grow(self) -> None:
        self._height = self._height + 2.1
        self._nutirtional_value = self._nutirtional_value + 0.5
        
        
    def age(self) -> None:
        super().age()
        self._nutirtional_value = self._nutirtional_value + 0.5

if __name__ == "__main__":
    print("=== Garden Plant Types ===")
    print("=== Flower")
    rose = Flower("rose", 15.0, 10, "red")
    rose.show()
    print("[asking the rose to bloom]")
    rose.bloom()
    rose.show()
    print()
    print("=== Tree")
    oak = Tree("oak", 200.0, 365, 5.0)
    oak.show()
    print("[asking the oak to produce shade]")
    oak.produce_shade()
    print()
    print("=== Vegetable")
    tomato = Vegetable("tomato", 5.0, 10, "April", 0)
    tomato.show()
    print("[make tomato grow and age for 20 days]")
    for _ in range(20):
        tomato.age()
        tomato.grow()
    tomato.show()