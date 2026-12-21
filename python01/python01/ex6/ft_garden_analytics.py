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
        self._stats = self._Stats()
    
    class _Stats:
        def __init__(self) -> None:
            self._calls_grow = 0
            self._calls_age = 0
            self._calls_show = 0
            
        def show(self):
            print(f"Stats: {self._calls_grow} grow, { self._calls_age} age, {self._calls_show} show")
                
    def show(self) -> None:
        print(f"{self._name}: {self._height:.1f}cm, {self._age} days old")
        self._stats._calls_show += 1
        
    def grow(self) -> None:
        self._height = self._height + 0.8
        self._stats._calls_grow += 1
        
    def age(self) -> None:
        self._age = self._age + 1
        self._stats._calls_age += 1
    
    def stats(self) -> None:
        self._stats.show()
    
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

    @staticmethod
    def older_than_a_year(day) -> bool:
        return day > 365

    @classmethod
    def create_anon(cls) -> "Plant":
        return cls("Unknown Plant", 0.0, 0)
    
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

class Seed(Flower):
    def __init__(self, name: str, height: float, age: int, color: str, seed: int) -> None:
        super().__init__(name, height, age, color)
        self._seed = seed

    def show(self) -> None:
        super().show()
        if self._is_bloom:
            print(f" Seeds: {self._seed}")
        else:
            print(" Seeds: 0")
        
    
    def grow(self) -> None:
        super().grow()
        self._height = self._height + 29.2
        
    def age(self) -> None:
        super().age()
        self._age = self._age + 19
        
class Tree(Plant):
    def __init__(self, name: str, height: float, age: int, trunk_diameter: float) -> None:
        super().__init__(name, height, age)
        self._trunk_diameter = trunk_diameter
        self._has_shade = False

    class _Stats:
        def __init__(self) -> None:
            self._calls_grow = 0
            self._calls_age = 0
            self._calls_show = 0
            self._calls_shade = 0
            
        def show(self):
            print(f"Stats: {self._calls_grow} grow, { self._calls_age} age, {self._calls_show} show")
            print(f" {self._calls_shade} shade")

    def show(self) -> None:
        super().show()
        print(f" Trunk diameter: {self._trunk_diameter:.1f}cm")

    # def stats(self) -> None:
    #     self._stats.show()
    #     print(f" {self._stats._calls_shade} shade")
    
    def produce_shade(self) -> None:
        print(f"Tree {self._name} now produces a shade of {self._height} long and {self._trunk_diameter} wide.")
        self._has_shade = True
        self._stats._calls_shade += 1

class Vegetable(Plant):
    def __init__(self, name: str, height: float, age: int, harvest_season: str, nutirtional_value: int) -> None:
        super().__init__(name, height, age)
        self._harvest_season = harvest_season
        self._nutirtional_value = nutirtional_value
    
    def show(self) -> None:
        super().show()
        print(f" Harvest season: {self._harvest_season}")
        print(f" Nutritional value: {round(self._nutirtional_value)}")

    def grow(self) -> None:
        self._height = self._height + 2.1
        self._nutirtional_value += 0.5
        
        
    def age(self) -> None:
        super().age()
        self._nutirtional_value += 0.5

def display_statistics(plant: Plant) -> None:
    plant.stats()


if __name__ == "__main__":
    print("=== Garden statiistics ===")
    print("=== Check year-old")
    print(f"Is 30 days more than a year? -> {Plant.older_than_a_year(30)}")
    print(f"Is 400 days more than a year? -> {Plant.older_than_a_year(400)}")
    print()
    
    print("=== Flower")
    rose = Flower("rose", 15.0, 10, "red")
    rose.show()
    print("[statistics for Rose]")
    display_statistics(rose)
    print("[asking the rose to grow and bloom]")
    rose.grow()
    rose.bloom()
    rose.show()
    print("[statistics for Rose]")
    display_statistics(rose)
    print()
    
    print("=== Tree")
    oak = Tree("oak", 200.0, 365, 5.0)
    oak.show()
    print("[statistics for Oak]")
    display_statistics(oak)
    print("[asking the oak to produce shade]")
    oak.produce_shade()
    print("[statistics for Oak]")
    display_statistics(oak)
    print()
    
    print("=== Seed")
    seed = Seed("sunflower", 80.0, 45, "yellow", 42)
    seed.show()
    print("[make sunflower grow, age and bloom]")
    seed.grow()
    seed.age()
    seed.bloom()
    seed.show()
    print("[statistics for Sunflower]")
    display_statistics(seed)
    print()
    
    print("=== Anonymous")
    anon = Plant.create_anon()
    anon.show()
    display_statistics(anon)
    