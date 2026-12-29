if CheckGameFlag(460) == true and CheckGameFlag(688) == false then
  ChangeScript("/script/sub00/sub_0025p.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 25 then
  ChangeScript("/script/sub00/sub_0025d.lbn")
  return
elseif CheckGameFlag(461) == true and CheckGameFlag(459) == false and CheckGameFlag(460) == false and (GetJobLevel(0) < 40 and GetJob(0) == 7 or GetJob(0) ~= 7 and GetJob(0) ~= 14) then
  ChangeScript("/script/sub00/sub_0025b.lbn")
  return
elseif CheckGameFlag(458) == true and CheckGameFlag(459) == false and CheckGameFlag(460) == false and (GetJobLevel(0) < 40 and GetJob(0) == 7 or GetJob(0) ~= 7 and GetJob(0) ~= 14) then
  ChangeScript("/script/sub00/sub_0025b.lbn")
  return
elseif CheckGameFlag(459) == true and CheckGameFlag(460) == false and (GetJobLevel(0) < 40 and GetJob(0) == 7 or GetJob(0) ~= 7 and GetJob(0) ~= 14) then
  ChangeScript("/script/sub00/sub_0025d.lbn")
  return
elseif CheckGameFlag(459) == true and CheckGameFlag(462) == true then
  ChangeScript("/script/sub00/sub_0025c.lbn")
  return
elseif CheckGameFlag(458) == true then
  ChangeScript("/script/sub00/sub_0025d.lbn")
  return
elseif GetGameProgress() >= 700 and CheckGameFlag(458) == false and (GetJobLevel(0) >= 40 and GetJob(0) == 7 or GetJob(0) == 14) then
  ChangeScript("/script/sub00/sub_0025e.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0025b.lbn")
  return
end
