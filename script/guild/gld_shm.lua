if GetJob(0) == 0 then
  ChangeScript("/script/guild/gld_jobchg_shm.lbn")
  return
elseif GetJob(0) == 15 then
  ChangeScript("/script/guild/gld_limit_shm.lbn")
  return
else
  ChangeScript("/script/guild/gld_jobchg_shm2.lbn")
  return
end
