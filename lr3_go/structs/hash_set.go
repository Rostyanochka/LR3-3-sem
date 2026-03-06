package structs

import (
	"fmt"
)

const initialCapacity = 16

// HashNode represents an element in the HashSet bucket chain
type HashNode struct {
	Value string
	Next  *HashNode
}

// HashSet is a Go implementation of a hash set with chaining
type HashSet struct {
	buckets  []*HashNode
	size     int
	capacity int
}

// NewHashSet creates an empty HashSet
func NewHashSet() *HashSet {
	return &HashSet{
		buckets:  make([]*HashNode, initialCapacity),
		size:     0,
		capacity: initialCapacity,
	}
}

// Clear removes all elements from the set
func (hs *HashSet) Clear() {
	hs.buckets = make([]*HashNode, hs.capacity)
	hs.size = 0
}

// hashFunction calculates the bucket index for a given string
func (hs *HashSet) hashFunction(value string) int {
	var hash uint
	for i := 0; i < len(value); i++ {
		hash = (hash * 31) + uint(value[i])
	}
	return int(hash % uint(hs.capacity))
}

// resize doubles the capacity and rehashes all elements
func (hs *HashSet) resize() {
	newCapacity := hs.capacity * 2
	newBuckets := make([]*HashNode, newCapacity)

	for i := 0; i < hs.capacity; i++ {
		current := hs.buckets[i]
		for current != nil {
			next := current.Next

			// Calculate new index
			var newHash uint
			for j := 0; j < len(current.Value); j++ {
				newHash = (newHash * 31) + uint(current.Value[j])
			}
			newIndex := int(newHash % uint(newCapacity))

			// Insert at the beginning of the new bucket
			current.Next = newBuckets[newIndex]
			newBuckets[newIndex] = current

			current = next
		}
	}

	hs.buckets = newBuckets
	hs.capacity = newCapacity
}

// Add inserts a value into the set if it doesn't already exist
func (hs *HashSet) Add(value string) {
	if hs.Contains(value) {
		return
	}

	// Resize if load factor >= 0.75
	if float64(hs.size) >= float64(hs.capacity)*0.75 {
		hs.resize()
	}

	index := hs.hashFunction(value)
	hs.buckets[index] = &HashNode{
		Value: value,
		Next:  hs.buckets[index],
	}
	hs.size++
}

// Remove deletes a value from the set
func (hs *HashSet) Remove(value string) bool {
	index := hs.hashFunction(value)
	current := hs.buckets[index]
	var prev *HashNode

	for current != nil {
		if current.Value == value {
			if prev == nil {
				hs.buckets[index] = current.Next
			} else {
				prev.Next = current.Next
			}
			hs.size--
			return true
		}
		prev = current
		current = current.Next
	}
	return false
}

// Contains checks if a value exists in the set
func (hs *HashSet) Contains(value string) bool {
	index := hs.hashFunction(value)
	current := hs.buckets[index]
	for current != nil {
		if current.Value == value {
			return true
		}
		current = current.Next
	}
	return false
}

// PrintAll prints all elements in the set
func (hs *HashSet) PrintAll() {
	for i := 0; i < hs.capacity; i++ {
		current := hs.buckets[i]
		for current != nil {
			fmt.Println(current.Value)
			current = current.Next
		}
	}
}

// GetSize returns the number of elements in the set
func (hs *HashSet) GetSize() int {
	return hs.size
}
