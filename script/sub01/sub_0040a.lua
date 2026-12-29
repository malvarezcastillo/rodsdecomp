if CheckGameFlag(792) == true then
  ChangeScript("/script/sub01/sub_0040b.lbn")
  return
elseif CheckGameFlag(792) == false and GetQuestID() ~= -1 and GetQuestID() ~= 40 then
  ChangeScript("/script/sub01/sub_0040d.lbn")
  return
elseif CheckGameFlag(793) == true and CheckGameFlag(791) == false and CheckGameFlag(792) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 1 and GetJob(0) ~= 8 then
  ChangeScript("/script/sub01/sub_0040f.lbn")
  return
elseif CheckGameFlag(790) == true and CheckGameFlag(791) == false and CheckGameFlag(792) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 1 and GetJob(0) ~= 8 then
  ChangeScript("/script/sub01/sub_0040f.lbn")
  return
elseif CheckGameFlag(791) == true and CheckGameFlag(792) == false and (GetJobLevel(0) < 20 and GetJob(0) == 1 or GetJob(0) ~= 8 and GetJob(0) ~= 1) then
  ChangeScript("/script/sub01/sub_0040d.lbn")
  return
elseif CheckGameFlag(791) == true and CheckGameFlag(792) == false and CheckGameFlag(795) == true then
  ChangeScript("/script/sub01/sub_0040c.lbn")
  return
elseif CheckGameFlag(790) == true and CheckGameFlag(792) == false then
  ChangeScript("/script/sub01/sub_0040d.lbn")
  return
elseif GetGameProgress() >= 500 and CheckGameFlag(792) == false and (GetJobLevel(0) >= 20 and GetJob(0) == 1 or GetJob(0) == 8) then
  ChangeScript("/script/sub01/sub_0040e.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0040f.lbn")
  return
end
