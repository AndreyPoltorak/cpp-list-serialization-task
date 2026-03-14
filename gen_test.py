with open("inlet.in", "w") as f:
    for i in range(1000000):
        # Текст;индекс_рандомного_узла (пусть ссылается на i-1)
        f.write(f"Sample data string number {i};{i-1}\n")