string standalone.getting_the_root_domain(String email)
{
domain = email.getSuffix("@");
if(domain.length() - 1 - domain.lastIndexOf(".") == 2)
{
	if(email.getSuffix("@").getOccurenceCount(".") > 2)
	{
		last_part = domain.subString(0,domain.lastIndexOf("."));
		second_last = domain.subString(0,last_part.lastIndexOf("."));
		root_domain = domain.subString(second_last.lastIndexOf(".") + 1,domain.length());
		return root_domain;
	}
	else
	{
		return email.getSuffix("@");
	}
}
else
{
	if(email.getSuffix("@").getOccurenceCount(".") >= 2)
	{
		last_part = domain.subString(0,domain.lastIndexOf("."));
		root_domain = domain.subString(last_part.lastIndexOf(".") + 1,domain.length());
		return root_domain;
	}
	else
	{
		return email.getSuffix("@");
	}
}
return "success";
}