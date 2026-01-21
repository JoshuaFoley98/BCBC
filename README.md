BCBC Readme doc
====

# Bracket Comma Bracket Comma (BCBC) is an automated data entry tool
NOTE: as of current update, table creation is not implemented.
## What does BCBC do?
- BCBC formats your textfiles into mySQL table definitions or data insertion definition

## What does BCBC not do?
- BCBC does not do checks or constraints
- BCBC does not do selections
- BCBC does not actually make databases (it just spits out formatted text)

## How do I use BCBC?	
1. provide BCBC with your table definition or data insertion definition text file
2. enter into the console how you'd like it to output (table def or data def)
3. when BCBC creates the output text file, paste it into your SQL script

## Why make BCBC?
	I made this because I felt separating my data with commas slowed my typing speed.
	and in files where data insertion is over 200 lines, I want to get that done faster.
	The primary goal was to insert data without pressing comma or shift.
	
## How do I format my text files for ASQuer?
- first line is always table name
- in data insertion, every following line is a piece of data
- in a table file, lines meaning alternates
	- first line is column header
	- next line is data type
- primary and foreign keys are built towards end
- ++ closes data entry row
- ** closes data entry or table

---

## Sample inputs:

----
### **Sample Data input**
>Houses
>'Evergreen'
>'Terr'
>'Pressboard Estates'
>742
>'1989-05-19'
>1
>++
>'Beacon'
>'St'
>'Beacon Hill'
>84
>'1969-02-10'
>0
>++

**Sample Data Output:**
```
INSERT INTO Houses VALUES
('Evergreen','Terr','Pressboard Estates',742,'1989-05-19',1),
('Beacon','St','Beacon Hill',84,'1969-02-10',0);
```

----


### Sample table creation input
> Houses
> Street_Name
> vr 30
> Street_Type
> cr 4
> Neighbourhood_Name
> vr 30
> Address
> it
> Built
> dt
> Has_Driveway
> bl
> pk
> address
> fk
> Neighbourhood_Name
> ref
> Neighbourhoods
> ditto
> ++

 **sample table output**
```
CREATE TABLE Houses (
	Street_Name VARCHAR(30),
	Street_Type CHAR(4),
	Neighbourhood_Name VARCHAR(30),
	Address INT,
	Built DATE,
	Has_Driveway BOOL,
	PRIMARY KEY (Address)
	FOREIGN KEY (Neighbourhood_Name) REFERENCES Neighbourhoods(Neighbourhood_Name)
);
```
----
### Datatype shortforms:
vr *n* - VARCHAR (*n*)
cr *n* - CHAR (*n*)

| shortform  | longform   | example |
|:----------:|:----------|:--------|
|vr *n*      |VARCHAR (*n*)   | vc 15|
|cr *n*   |CHAR (*n*)   | cr 3|
|it   |INT   |
|bl | BOOL|
|dt|DATE|
|yr|YEAR

---
### Primary and foreign keys
primary keys and foreign keys are established  at the end of the table defintion
- to establish a primary key, put pk on one line, and the primary key on the following line
*ex:*
```
pk
name
```
- to establish a joint primary key (two keys acting as pk) put "jpk" on one line and the keys on the following lines
*ex:*
```
jpk
lastName
FirstName
```
- to establish a foreign key, put "fk" on one line, the key on the next line, then the referenced table, and the key's name on the other table
*ex:*
```
fk
family
familyTable
familyName

// if the two keys are the same, just write ditto

fk
familyName
familyTable
ditto
```
