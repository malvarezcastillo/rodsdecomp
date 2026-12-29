if CheckGameFlag(809) == true then
  ChangeScript("/script/sub01/sub_0042b.lbn")
  return
elseif CheckGameFlag(809) == false and GetQuestID() ~= -1 and GetQuestID() ~= 42 then
  ChangeScript("/script/sub01/sub_0042d.lbn")
  return
elseif CheckGameFlag(810) == true and CheckGameFlag(808) == false and CheckGameFlag(809) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 5 and GetJob(0) ~= 12 then
  ChangeScript("/script/sub01/sub_0042f.lbn")
  return
elseif CheckGameFlag(807) == true and CheckGameFlag(808) == false and CheckGameFlag(809) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 5 and GetJob(0) ~= 12 then
  ChangeScript("/script/sub01/sub_0042f.lbn")
  return
elseif CheckGameFlag(808) == true and CheckGameFlag(809) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 5 and GetJob(0) ~= 12 then
  ChangeScript("/script/sub01/sub_0042d.lbn")
  return
elseif CheckGameFlag(808) == true and CheckGameFlag(809) == false and CheckGameFlag(811) == true then
  ChangeScript("/script/sub01/sub_0042c.lbn")
  return
elseif CheckGameFlag(807) == true and CheckGameFlag(809) == false then
  ChangeScript("/script/sub01/sub_0042d.lbn")
  return
elseif GetGameProgress() >= 500 and CheckGameFlag(809) == false and GetJobLevel(0) >= 20 and GetJob(0) == 5 or GetJob(0) == 12 then
  ChangeScript("/script/sub01/sub_0042e.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0042f.lbn")
  return
end
