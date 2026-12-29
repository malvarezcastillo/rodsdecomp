local local1 = 20
if CheckGameFlag(422) == true then
  ChangeScript("/script/sub04/sub_0109b.lbn")
  return
elseif CheckGameFlag(421) == true and GetItemNum(1, local1) >= 1 then
  ChangeScript("/script/sub04/sub_0109c.lbn")
  return
elseif CheckGameFlag(420) == true then
  ChangeScript("/script/sub04/sub_0109d.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 109 then
  ChangeScript("/script/sub04/sub_0109d.lbn")
  return
elseif GetGameProgress() >= 900 and CheckGameFlag(420) == false then
  ChangeScript("/script/sub04/sub_0109e.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0109f.lbn")
  return
end
