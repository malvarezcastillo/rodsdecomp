if CheckGameFlag(1835) == false then
  ChangeScript("/script/sub04/sub_0091a.lbn")
  return
elseif CheckGameFlag(1835) == true and CheckGameFlag(1840) == false then
  ChangeScript("/script/sub04/sub_0091k.lbn")
  return
elseif CheckGameFlag(660) == true and CheckGameFlag(661) == false or GetJob(0) == 15 and GetJobLevel(0) >= 20 and CheckGameFlag(661) == false and CheckGameFlag(1860) == false then
  ChangeScript("/script/sub04/sub_0093a.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0100a.lbn")
  return
end
