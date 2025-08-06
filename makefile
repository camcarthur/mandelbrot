CXX=g++
Mandelbrot:main.cpp
	$(CXX) $< -o $@

run: Mandelbrot
	./$<

clean:
	rm Mandelbrot