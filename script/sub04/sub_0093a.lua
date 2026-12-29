if GetQuestID() ~= -1 and GetQuestID() ~= 93 then
  ChangeScript("/script/sub04/sub_0093d.lbn")
  return
elseif CheckGameFlag(660) == true and (GetJobLevel(0) < 20 or GetJob(0) ~= 15) then
  ChangeScript("/script/sub04/sub_0093d.lbn")
  return
elseif CheckGameFlag(660) == true and CheckGameFlag(663) == true then
  ChangeScript("/script/sub04/sub_0093c.lbn")
  return
elseif CheckGameFlag(659) == true then
  ChangeScript("/script/sub04/sub_0093d.lbn")
  return
elseif CheckGameFlag(659) == false then
  ChangeScript("/script/sub04/sub_0093e.lbn")
  return
end
