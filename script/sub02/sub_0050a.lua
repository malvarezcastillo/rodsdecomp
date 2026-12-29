if CheckGameFlag(967) == true then
  ChangeScript("/script/sub02/sub_0050b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 50 then
  ChangeScript("/script/sub02/sub_0050d.lbn")
  return
elseif CheckGameFlag(968) == true and CheckGameFlag(966) == false and CheckGameFlag(967) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 7 and GetJob(0) ~= 14 then
  ChangeScript("/script/sub02/sub_0050f.lbn")
  return
elseif CheckGameFlag(965) == true and CheckGameFlag(966) == false and CheckGameFlag(967) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 7 and GetJob(0) ~= 14 then
  ChangeScript("/script/sub02/sub_0050f.lbn")
  return
elseif CheckGameFlag(966) == true and CheckGameFlag(967) == false and (GetJobLevel(0) < 20 and GetJob(0) == 7 or GetJob(0) ~= 7 and GetJob(0) ~= 14) then
  OffGameFlag(969)
  ChangeScript("/script/sub02/sub_0050d.lbn")
  return
elseif CheckGameFlag(966) == true and CheckGameFlag(967) == false and CheckGameFlag(969) == true then
  ChangeScript("/script/sub02/sub_0050c.lbn")
  return
elseif CheckGameFlag(965) == true and CheckGameFlag(967) == false then
  ChangeScript("/script/sub02/sub_0050d.lbn")
  return
elseif GetGameProgress() >= 500 and CheckGameFlag(967) == false and GetJobLevel(0) >= 20 and GetJob(0) == 7 or GetJob(0) == 14 then
  ChangeScript("/script/sub02/sub_0050e.lbn")
  return
else
  ChangeScript("/script/sub02/sub_0050f.lbn")
  return
end
