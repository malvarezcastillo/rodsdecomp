if CheckGameFlag(800) == true then
  ChangeScript("/script/sub01/sub_0041f.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 41 then
  ChangeScript("/script/sub01/sub_0041d.lbn")
  return
elseif CheckGameFlag(801) == true and CheckGameFlag(799) == false and CheckGameFlag(800) == false and (GetJobLevel(0) < 20 and GetJob(0) == 2 or GetJob(0) ~= 2 and GetJob(0) ~= 9) then
  ChangeScript("/script/sub01/sub_0041f.lbn")
  return
elseif CheckGameFlag(798) == true and CheckGameFlag(799) == false and CheckGameFlag(800) == false and (GetJobLevel(0) < 20 and GetJob(0) == 2 or GetJob(0) ~= 2 and GetJob(0) ~= 9) then
  ChangeScript("/script/sub01/sub_0041f.lbn")
  return
elseif CheckGameFlag(799) == true and CheckGameFlag(800) == false and (GetJobLevel(0) < 20 and GetJob(0) == 2 or GetJob(0) ~= 2 and GetJob(0) ~= 9) then
  ChangeScript("/script/sub01/sub_0041d.lbn")
  return
elseif CheckGameFlag(799) == true and CheckGameFlag(800) == false and CheckGameFlag(804) == true then
  ChangeScript("/script/sub01/sub_0041c.lbn")
  return
elseif CheckGameFlag(798) == true and CheckGameFlag(800) == false then
  ChangeScript("/script/sub01/sub_0041d.lbn")
  return
elseif GetGameProgress() >= 500 and CheckGameFlag(800) == false and (GetJobLevel(0) >= 20 and GetJob(0) == 2 or GetJob(0) == 9) then
  ChangeScript("/script/sub01/sub_0041e.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0041f.lbn")
  return
end
