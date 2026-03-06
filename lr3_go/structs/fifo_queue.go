package structs

import (
	"bufio"
	"fmt"
	"os"
)

// QueueNode represents an element in the FifoQueue
type QueueNode struct {
	Data string
	Next *QueueNode
}

// FifoQueue is a Go implementation of a FIFO queue
type FifoQueue struct {
	FrontPtr *QueueNode
	RearPtr  *QueueNode
}

// NewFifoQueue creates an empty FifoQueue
func NewFifoQueue() *FifoQueue {
	return &FifoQueue{
		FrontPtr: nil,
		RearPtr:  nil,
	}
}

// IsEmpty returns true if the queue is empty
func (fq *FifoQueue) IsEmpty() bool {
	return fq.FrontPtr == nil
}

// Clear removes all elements from the queue
func (fq *FifoQueue) Clear() {
	fq.FrontPtr = nil
	fq.RearPtr = nil
}

// Enqueue adds a new element to the back of the queue
func (fq *FifoQueue) Enqueue(value string) {
	newNode := &QueueNode{
		Data: value,
		Next: nil,
	}

	if fq.RearPtr == nil {
		fq.FrontPtr = newNode
		fq.RearPtr = newNode
	} else {
		fq.RearPtr.Next = newNode
		fq.RearPtr = newNode
	}
}

// Dequeue removes and returns the front element from the queue
func (fq *FifoQueue) Dequeue() string {
	if fq.FrontPtr == nil {
		fmt.Fprintln(os.Stderr, "ОШИБКА: Очередь пуста!")
		return ""
	}

	value := fq.FrontPtr.Data
	fq.FrontPtr = fq.FrontPtr.Next

	// If queue becomes empty, reset RearPtr
	if fq.FrontPtr == nil {
		fq.RearPtr = nil
	}

	return value
}

// Front returns the front element without removing it
func (fq *FifoQueue) Front() string {
	if fq.FrontPtr == nil {
		fmt.Fprintln(os.Stderr, "ОШИБКА: Очередь пуста!")
		return ""
	}
	return fq.FrontPtr.Data
}

// Display prints the queue from front to back
func (fq *FifoQueue) Display() {
	fmt.Print("Очередь FIFO (спереди назад): ")
	current := fq.FrontPtr
	for current != nil {
		fmt.Printf("%s ", current.Data)
		current = current.Next
	}
	fmt.Println()
}

// ReadFile populates the queue from a text file
func (fq *FifoQueue) ReadFile(filename string) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Не могу открыть файл %s\n", filename)
		return
	}
	defer file.Close()

	fq.Clear()
	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		if line != "" {
			fq.Enqueue(line)
		}
	}
	if err := scanner.Err(); err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Ошибка чтения файла %s\n", filename)
	}
}

// WriteFile writes the queue to a text file
func (fq *FifoQueue) WriteFile(filename string) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "ОШИБКА: Не могу создать файл %s\n", filename)
		return
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	current := fq.FrontPtr
	for current != nil {
		fmt.Fprintln(writer, current.Data)
		current = current.Next
	}
	writer.Flush()
}
