"""Sum of odd squares"""

def squares(num: int) -> int:
    """Returns the square of an integer"""
    return num * num

def is_odd_square(num: int) -> bool:
    """Determines is an integer is odd an odd square"""
    return num % 2 != 0    

squares_list: list[int] = [squares(i) for i in range(5)]
odd_squares: list[int] = [num for num in squares_list if is_odd_square(num)]

print(sum(odd_squares))