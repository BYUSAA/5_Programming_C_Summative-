PROJECTS := Project_3_Student_Records Project_4_Sales_Management Project_5_Document_Analyzer

.PHONY: all test check clean project3 project4 project5 bash-test arduino-diagram-test sanitize-test

all: project3 project4 project5

project3:
	$(MAKE) -C Project_3_Student_Records all

project4:
	$(MAKE) -C Project_4_Sales_Management all

project5:
	$(MAKE) -C Project_5_Document_Analyzer all

arduino-diagram-test:
	python3 Project_1_Arduino_Occupancy/tests/validate_wokwi_diagram.py
	bash Project_1_Arduino_Occupancy/tests/verify_wokwi_sync.sh

bash-test:
	bash Project_2_Linux_Monitoring/tests/run_tests.sh
	bash Project_1_Arduino_Occupancy/tests/verify_sketch.sh
	$(MAKE) arduino-diagram-test

test:
	$(MAKE) -C Project_3_Student_Records test
	$(MAKE) -C Project_4_Sales_Management test
	$(MAKE) -C Project_5_Document_Analyzer test
	$(MAKE) bash-test

check: all test
	bash -n Project_2_Linux_Monitoring/scripts/system_monitor.sh
	for f in Project_2_Linux_Monitoring/lib/*.sh; do bash -n "$$f"; done
	for f in Project_2_Linux_Monitoring/tests/*.sh; do bash -n "$$f"; done

clean:
	for project in $(PROJECTS); do $(MAKE) -C $$project clean; done

# Optional stronger runtime checks; requires compiler AddressSanitizer support.
sanitize-test:
	$(MAKE) clean
	$(MAKE) CFLAGS="-std=c11 -Wall -Wextra -Werror -pedantic -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer" all test
