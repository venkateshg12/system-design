/*
When a subclass overrides a method, it can return the same type as the parent or a more specific (narrower) subtype, 
so code expecting the parent type can still safely use the returned object.
*/

/*
Return Type Rule: A subtype's overridden method may return the same type or a narrower subtype of the supertype's 
return type, allowing the subtype to remain safely substitutable for the supertype.

*/

/*
  Return Type Rule:
 
  A subtype's overridden method can return:
  1. The same type as the parent, OR
  2. A narrower (more specific) subtype of the parent's return type.
 
  This is called a Covariant Return Type.
 */

class Animal {

    public void eat() {
        System.out.println("Animal is eating");
    }
}

class Dog extends Animal {

    public void bark() {
        System.out.println("Dog is barking");
    }
}


// Parent class
class Parent {

    public Animal getAnimal() {
        System.out.println("Parent: Returning Animal");
        return new Animal();
    }
}


// Child class
class Child extends Parent {

    // Dog is a subtype of Animal
    // Therefore, returning Dog is allowed.
    @Override
    public Dog getAnimal() {
        System.out.println("Child: Returning Dog");
        return new Dog();
    }
}


// Client depends only on Parent
class Client {

    private Parent p;

    public Client(Parent p) {
        this.p = p;
    }

    public void getAnimalFromParent() {

        Animal animal = p.getAnimal();

        animal.eat();
    }
}


public class ReturnTypeRule {

    public static void main(String[] args) {

        // Child object is substituted for Parent
        Parent child = new Child();

        Client client = new Client(child);

        client.getAnimalFromParent();
    }
}

/*

Return Type Rule: When a subclass overrides a method, it can return the same type or a more specific (narrower) 
subtype of the parent's return type. This allows the subclass to safely replace the parent without breaking 
the code that uses it. This is called a covariant return type.

*/