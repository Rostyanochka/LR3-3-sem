package structs

import (
	"bufio"
	"fmt"
	"os"
)

// StackNode represents an element in the LifoStack
type StackNode struct {
	Data string
	Next *StackNode
}

// LifoStack is a Go implementation of a LIFO stack
type LifoStack struct {
	TopElement *StackNode
}

// NewLifoStack creates an empty LifoStack
func NewLifoStack() *LifoStack {
	return &LifoStack{
		TopElement: nil,
	}
}

// IsEmpty returns true if the stack is empty
func (ls *LifoStack) IsEmpty() bool {
	return ls.TopElement == nil
}

// Clear removes all elements from the stack
func (ls *LifoStack) Clear() {
	ls.TopElement = nil
}

// Push adds a new element to the top of the stack
func (ls *LifoStack) Push(value string) {
	ls.TopElement = &StackNode{
		Data: value,
		Next: ls.TopElement,
	}
}

// Pop removes and returns the top element of the stack
func (ls *LifoStack) Pop() string {
	if ls.TopElement == nil {
		fmt.Fprintln(os.Stderr, "ОШИБКА: Стек пуст!")
		return ""
	}

	value := ls.TopElement.Data
	ls.TopElement = ls.TopElement.Next
	return value
}

// Peek returns the top element without removing it
func (ls *LifoStack) Peek() string {
	if ls.TopElement == nil {
		fmt.Fprintln(os.Stderr, "ОШИБКА: Стек пуст!")
		return ""
	}
	return ls.TopElement.Data
}

// Display prints the stack from top to bottom
func (ls *LifoStack) Display() {
	fmt.Print("Стек LIFO (сверху вниз): ")
	current := ls.TopElement
	for current != nil {
		fmt.Printf("%s ", current.Data)
		current = current.Next
	}
	fmt.Println()
}

// ReadFile populates the stack from a text file
func (ls *LifoStack) ReadFile(filename string) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Не могу открыть файл %s\n", filename)
		return
	}
	defer file.Close()

	ls.Clear()
	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		if line != "" {
			ls.Push(line)
		}
	}
	if err := scanner.Err(); err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Ошибка чтения файла %s\n", filename)
	}
}

// WriteFile writes the stack to a text file
func (ls *LifoStack) WriteFile(filename string) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Не могу создать файл %s\n", filename)
		return
	}
	defer file.Close()

	// Using a temporary stack to reverse order for writing (like original C++ code)
	tempStack := NewLifoStack()
	current := ls.TopElement
	for current != nil {
		tempStack.Push(current.Data)
		current = current.Next
	}

	writer := bufio.NewWriter(file)
	for !tempStack.IsEmpty() {
		fmt.Fprintln(writer, tempStack.Pop())
	}
	writer.Flush()
}
