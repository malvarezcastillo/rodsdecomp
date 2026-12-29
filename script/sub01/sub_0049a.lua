if CheckGameFlag(960) == true then
  ChangeScript("/script/sub01/sub_0049b.lbn")
  return
elseif CheckGameFlag(960) == false and GetQuestID() ~= -1 and GetQuestID() ~= 49 then
  ChangeScript("/script/sub01/sub_0049d.lbn")
  return
elseif CheckGameFlag(961) == true and CheckGameFlag(959) == false and CheckGameFlag(960) == false and (GetJobLevel(0) < 20 and GetJob(0) == 4 or GetJob(0) ~= 4 and GetJob(0) ~= 11) then
  ChangeScript("/script/sub01/sub_0049f.lbn")
  return
elseif CheckGameFlag(958) == true and CheckGameFlag(959) == false and CheckGameFlag(960) == false and (GetJobLevel(0) < 20 and GetJob(0) == 4 or GetJob(0) ~= 4 and GetJob(0) ~= 11) then
  ChangeScript("/script/sub01/sub_0049f.lbn")
  return
elseif CheckGameFlag(959) == true and CheckGameFlag(960) == false and (GetJobLevel(0) < 20 and GetJob(0) == 4 or GetJob(0) ~= 4 and GetJob(0) ~= 11) then
  OffGameFlag(962)
  ChangeScript("/script/sub01/sub_0049d.lbn")
  return
elseif CheckGameFlag(959) == true and CheckGameFlag(960) == false and CheckGameFlag(962) == true then
  ChangeScript("/script/sub01/sub_0049c.lbn")
  return
elseif CheckGameFlag(958) == true and CheckGameFlag(960) == false then
  ChangeScript("/script/sub01/sub_0049d.lbn")
  return
elseif GetGameProgress() >= 500 and CheckGameFlag(960) == false and GetJobLevel(0) >= 20 and GetJob(0) == 4 or GetJob(0) == 11 then
  ChangeScript("/script/sub01/sub_0049e.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0049f.lbn")
  return
end
