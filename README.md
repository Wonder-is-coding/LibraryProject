# LibraryProject

1. Media Class
The Media class is the parent class for Books and Movies. It stores information shared by all library items.
Variables:
•	title: Stores the item's title.
•	itemId: Unique identification number.
•	timesCheckedOut: Tracks how many times an item has been borrowed.
•	isCheckedOut: Tracks whether the item is currently borrowed.
•	dueDate: Stores the item's return deadline.
Functions:
•	Media(): Initializes the item's information.
•	display(): Displays general item information.
•	getType(): Returns the type of media.
•	getTitle(): Returns the item's title.
•	getItemId(): Returns the item's ID.
•	getIsCheckedOut(): Checks whether the item is borrowed.
•	getTimesCheckedOut(): Returns the number of times borrowed.
•	setIsCheckedOut(): Updates the item's availability.
•	setTimesCheckedOut(): Updates the checkout count.
•	setDueDate(): Sets the return deadline.
•	calculateLateFee(): Calculates the fee for returning an item late.
2. Book Class
The Book class inherits from Media and stores additional information specific to books.
Variables:
•	author: Name of the book's author.
•	genre: Book category.
•	pageCount: Number of pages.
Functions:
•	Book(): Initializes a new book.
•	display(): Displays the book's information.
•	getType(): Returns "Book" as the media type.
3. Movie Class
The Movie class inherits from Media and stores information specific to movies.
Variables:
•	director: Movie director's name.
•	genre: Movie category.
•	runtime: Movie length in minutes.
Functions:
•	Movie(): Initializes a new movie.
•	display(): Displays the movie's information.
•	getType(): Returns "Movie" as the media type.
4. Member Class
The Member class represents people registered with the library. It keeps track of borrowed items and outstanding fines.
Variables:
•	name: Member's name.
•	memberId: Unique member identification number.
•	borrowedItems: Stores the items borrowed by the member.
•	outstandingFines: Tracks unpaid late fees.
Functions:
•	Member(): Initializes a new member.
•	checkOutItem(): Adds an item to the member's borrowed items.
•	returnItem(): Removes a returned item from the member's borrowed items.
•	display(): Displays member information and borrowed items.
•	getMemberId(): Returns the member's ID.
•	getName(): Returns the member's name.
•	getOutstandingFines(): Returns the member's unpaid fines.
•	addFine(): Adds a late fee to the member's account.
•	getBorrowedItems(): Returns the member's borrowed items.
5. Library Class
The Library class manages the entire library system. It stores the catalog and registered members and handles the main library operations.
Variables:
•	catalog: Stores all books and movies in the library.
•	members: Stores all registered members.
Functions:
•	findMedia(): Searches for an item using its ID.
•	findMember(): Searches for a member using their ID.
•	addBook(): Creates and adds a new book to the catalog.
•	addMovie(): Creates and adds a new movie to the catalog.
•	registerMember(): Registers a new library member.
•	viewCatalog(): Displays all available catalog items.
•	viewByType(): Displays items based on their type.
•	searchByTitle(): Searches for an item by its title.
•	checkOutMedia(): Allows a registered member to borrow an available item.
•	returnMedia(): Processes an item's return and calculates any late fees.
•	removeMedia(): Removes an item from the catalog.
•	saveToFile(): Saves library information into a file.
•	loadFromFile(): Reads previously saved information from a file.
6. Main Function
The main function runs the Library Management System. It displays a menu and allows users to select different operations.
It uses a switch statement to process the user's choice and call the appropriate Library function. A loop keeps the menu running until the user chooses to exit.

UML
 

