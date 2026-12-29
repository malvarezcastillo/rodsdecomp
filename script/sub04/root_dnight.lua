if CheckGameFlag(1845) == false then
  ChangeScript("/script/sub04/sub_0090j.lbn")
  return
elseif CheckGameFlag(667) == true and CheckGameFlag(668) == false or GetJob(0) == 16 and GetJobLevel(0) >= 20 and (CheckGameFlag(668) == false or CheckGameFlag(693) == true) and CheckGameFlag(1852) == false then
  ChangeScript("/script/sub04/sub_0092a.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0099a.lbn")
  return
end
