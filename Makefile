build:
	gcc main.c -o lanParty
run:
	./lanParty ./date/t1/c.in ./date/t1/d.in 

	./lanParty ./date/t2/c.in ./date/t2/d.in
	./lanParty ./date/t3/c.in ./date/t3/d.in

	./lanParty ./date/t4/c.in ./date/t4/d.in
	./lanParty ./date/t5/c.in ./date/t5/d.in
	./lanParty ./date/t6/c.in ./date/t6/d.in
	./lanParty ./date/t7/c.in ./date/t7/d.in
	./lanParty ./date/t8/c.in ./date/t8/d.in
	./lanParty ./date/t9/c.in ./date/t9/d.in
clean:
	rm lanParty
