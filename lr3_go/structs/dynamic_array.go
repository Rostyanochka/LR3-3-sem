package structs

import (
	"bufio"
	"fmt"
	"os"
)

// DynamicArray is a Go implementation of the C++ DynamicArray class.
type DynamicArray struct {
	elements []string
	count    int
	maxSize  int
}

// NewDynamicArray creates a new DynamicArray with an optional starting capacity.
func NewDynamicArray(startSize ...int) *DynamicArray {
	size := 10
	if len(startSize) > 0 && startSize[0] > 0 {
		size = startSize[0]
	}
	return &DynamicArray{
		elements: make([]string, size),
		count:    0,
		maxSize:  size,
	}
}

// resize is a private helper method to grow the array.
func (da *DynamicArray) resize(newSize int) {
	newElements := make([]string, newSize)
	copy(newElements, da.elements[:da.count])
	da.elements = newElements
	da.maxSize = newSize
}

// Push adds a new string to the end of the array.
func (da *DynamicArray) Push(value string) {
	if da.count >= da.maxSize {
		da.resize(da.maxSize * 2)
	}
	da.elements[da.count] = value
	da.count++
}

// InsertAt inserts a string at the specified position.
func (da *DynamicArray) InsertAt(position int, value string) {
	if position < 0 || position > da.count {
		fmt.Fprintln(os.Stderr, "ОШИБКА: Позиция вне границ массива!")
		return
	}
	if da.count >= da.maxSize {
		da.resize(da.maxSize * 2)
	}
	// Shift elements to the right
	for i := da.count; i > position; i-- {
		da.elements[i] = da.elements[i-1]
	}
	da.elements[position] = value
	da.count++
}

// Get returns the string at the specified position.
func (da *DynamicArray) Get(position int) string {
	if position < 0 || position >= da.count {
		fmt.Fprintln(os.Stderr, "ОШИБКА: Позиция вне границ массива!")
		return ""
	}
	return da.elements[position]
}

// RemoveAt removes the string at the specified position.
func (da *DynamicArray) RemoveAt(position int) {
	if position < 0 || position >= da.count {
		fmt.Fprintln(os.Stderr, "ОШИБКА: Позиция вне границ массива!")
		return
	}
	// Shift elements to the left
	for i := position; i < da.count-1; i++ {
		da.elements[i] = da.elements[i+1]
	}
	// Clear the last element to prevent memory leak
	da.elements[da.count-1] = ""
	da.count--
}

// Set replaces the string at the specified position.
func (da *DynamicArray) Set(position int, value string) {
	if position < 0 || position >= da.count {
		fmt.Fprintln(os.Stderr, "ОШИБКА: Позиция вне границ массива!")
		return
	}
	da.elements[position] = value
}

// Size returns the current number of elements.
func (da *DynamicArray) Size() int {
	return da.count
}

// IsEmpty returns true if there are no elements.
func (da *DynamicArray) IsEmpty() bool {
	return da.count == 0
}

// Clear removes all elements and resets capacity.
func (da *DynamicArray) Clear() {
	da.count = 0
	da.maxSize = 10
	da.elements = make([]string, da.maxSize)
}

// Display prints the array elements to standard output.
func (da *DynamicArray) Display() {
	fmt.Printf("Динамический массив [%d]: ", da.count)
	for i := 0; i < da.count; i++ {
		fmt.Printf("%s ", da.elements[i])
	}
	fmt.Println()
}

// ReadFile reads elements from a text file, line by line.
func (da *DynamicArray) ReadFile(filename string) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Не могу открыть файл %s\n", filename)
		return
	}
	defer file.Close()

	da.Clear()

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		if line != "" {
			da.Push(line)
		}
	}

	if err := scanner.Err(); err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Ошибка чтения файла %s\n", filename)
	}
}

// WriteFile writes the array elements to a text file.
func (da *DynamicArray) WriteFile(filename string) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Не могу создать файл %s\n", filename)
		return
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	for i := 0; i < da.count; i++ {
		fmt.Fprintln(writer, da.elements[i])
	}
	writer.Flush()
}
