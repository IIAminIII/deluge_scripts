string standalone.bubble_sort()
{
arr = {9,7,5,3,1};
n = arr.size();
swapped = false;
for each index i in arr
{
	for each index j in arr
	{
		if(j < n - i - 1)
		{
			a = arr.get(j);
			b = arr.get(j + 1);
			if(a > b)
			{
				arr.update(j,b);
				arr.update(j + 1,a);
				swapped = true;
			}	
		}
	}
	if(!swapped)
	{
		break;
	}
}
info arr;
return "success";
}