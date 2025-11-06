#include <iostream>

class Request {
	public:
	Request(int id, std::string message);
};

class RateLimitter {
	public:
	RateLimitter(std::string target, int policy);
	void accept(Request *req);
};
