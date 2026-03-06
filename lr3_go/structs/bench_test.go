package structs

import (
	"strconv"
	"testing"
)

// ==========================
// DynamicArray Benchmarks
// ==========================

func BenchmarkDynamicArrayPush(b *testing.B) {
	arr := NewDynamicArray()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		arr.Push(strconv.Itoa(i))
	}
}

func BenchmarkDynamicArrayGet(b *testing.B) {
	arr := NewDynamicArray()
	for i := 0; i < 1000; i++ {
		arr.Push(strconv.Itoa(i))
	}
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		arr.Get(i % 1000)
	}
}

func BenchmarkDynamicArrayInsertAt(b *testing.B) {
	arr := NewDynamicArray()
	for i := 0; i < 100; i++ {
		arr.Push(strconv.Itoa(i))
	}
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		arr.InsertAt(0, "x")
		arr.RemoveAt(0)
	}
}

// ==========================
// LinkedList Benchmarks
// ==========================

func BenchmarkLinkedListAddBack(b *testing.B) {
	ll := NewLinkedList()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		ll.AddBack(strconv.Itoa(i))
	}
}

func BenchmarkLinkedListAddFront(b *testing.B) {
	ll := NewLinkedList()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		ll.AddFront(strconv.Itoa(i))
	}
}

func BenchmarkLinkedListContains(b *testing.B) {
	ll := NewLinkedList()
	for i := 0; i < 1000; i++ {
		ll.AddBack(strconv.Itoa(i))
	}
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		ll.Contains(strconv.Itoa(i % 1000))
	}
}

// ==========================
// DoubleLinkedList Benchmarks
// ==========================

func BenchmarkDoubleLinkedListAddBack(b *testing.B) {
	dll := NewDoubleLinkedList()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		dll.AddBack(strconv.Itoa(i))
	}
}

func BenchmarkDoubleLinkedListAddFront(b *testing.B) {
	dll := NewDoubleLinkedList()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		dll.AddFront(strconv.Itoa(i))
	}
}

// ==========================
// LifoStack Benchmarks
// ==========================

func BenchmarkLifoStackPush(b *testing.B) {
	s := NewLifoStack()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		s.Push(strconv.Itoa(i))
	}
}

func BenchmarkLifoStackPushPop(b *testing.B) {
	s := NewLifoStack()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		s.Push("item")
		s.Pop()
	}
}

// ==========================
// FifoQueue Benchmarks
// ==========================

func BenchmarkFifoQueueEnqueue(b *testing.B) {
	q := NewFifoQueue()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		q.Enqueue(strconv.Itoa(i))
	}
}

func BenchmarkFifoQueueEnqueueDequeue(b *testing.B) {
	q := NewFifoQueue()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		q.Enqueue("item")
		q.Dequeue()
	}
}

// ==========================
// BinaryTree Benchmarks
// ==========================

func BenchmarkBinaryTreeInsert(b *testing.B) {
	bt := NewBinaryTree()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		bt.Insert(i)
	}
}

func BenchmarkBinaryTreeSearch(b *testing.B) {
	bt := NewBinaryTree()
	for i := 0; i < 1000; i++ {
		bt.Insert(i)
	}
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		bt.Search(i % 1000)
	}
}

// ==========================
// HashSet Benchmarks
// ==========================

func BenchmarkHashSetAdd(b *testing.B) {
	hs := NewHashSet()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		hs.Add(strconv.Itoa(i))
	}
}

func BenchmarkHashSetContains(b *testing.B) {
	hs := NewHashSet()
	for i := 0; i < 1000; i++ {
		hs.Add(strconv.Itoa(i))
	}
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		hs.Contains(strconv.Itoa(i % 1000))
	}
}

func BenchmarkHashSetAddRemove(b *testing.B) {
	hs := NewHashSet()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		key := strconv.Itoa(i % 100)
		hs.Add(key)
		hs.Remove(key)
	}
}
